#include "array.hpp"
#include <optional>
#include <zip.h>
#include <memory>
#include <set>
#include <algorithm>

#if defined(__ELF__)
#include <dlfcn.h>
#endif

namespace didpix::media {

namespace {

using Archive = std::unique_ptr<zip_t, decltype(&zip_discard)>;
using Source = std::unique_ptr<zip_source_t, decltype(&zip_source_free)>;

// Some Assimp builds export an unrelated zip_close with a different ABI.
// On ELF, bind the finalizer to the same provider as zip_open_from_source.
// A direct reference to the opener keeps that provider loaded for our lifetime.
auto archive_finalizer() -> decltype(&zip_close) {
#if defined(__ELF__)
    Dl_info opener{}, closer{};
    if (!dladdr(reinterpret_cast<const void *>(&zip_open_from_source), &opener) ||
        !dladdr(reinterpret_cast<const void *>(&zip_close), &closer)) {
        throw Unsupported("Cannot identify the ZIP backend");
    }
    if (opener.dli_fbase != closer.dli_fbase) {
        void *library = dlopen(opener.dli_fname, RTLD_LAZY | RTLD_LOCAL);
        if (!library) {
            throw Unsupported("Cannot open the ZIP backend");
        }
        auto close = reinterpret_cast<decltype(&zip_close)>(dlsym(library, "zip_close"));
        dlclose(library);
        if (!close) {
            throw Unsupported("Missing ZIP finalizer");
        }
        return close;
    }
#endif
    return &zip_close;
}

void valid(bool ok) {
    if (!ok) {
        throw Corrupt("Invalid NPZ archive");
    }
}

void name_check(std::string_view name) {
    if (name.empty() || name == "." || name == ".." || name.find_first_of("/\\") != name.npos ||
        name.find('\0') != name.npos) {
        throw Unsupported("Flat NPZ member name required");
    }
}

Archive open(Source &source, int mode) {
    valid(bool(source));
    Archive file(zip_open_from_source(source.get(), mode, nullptr), zip_discard);
    valid(bool(file));
    source.release();
    return file;
}

struct Directory {
    Input input;
    Archive file{nullptr, zip_discard};
    std::vector<std::string> names;

    std::optional<size_t> selected;

    Directory(io::Reader r, const Limits &limits, std::optional<std::string_view> wanted = {})
        : input(r, limits) {
        auto bytes = input.bytes();
        Source source(zip_source_buffer_create(bytes.data(), bytes.size(), 0, nullptr),
                      zip_source_free);
        file = open(source, ZIP_RDONLY);
        auto count = zip_get_num_entries(file.get(), 0);
        limits.check(count, 1, limits.records);
        size_t total = 0;
        std::set<std::string_view> seen;
        if (!wanted) {
            names.reserve(count);
        }
        for (zip_int64_t i = 0; i < count; ++i) {
            limits.checkpoint();
            auto raw = zip_get_name(file.get(), i, 0);
            valid(raw != nullptr);
            std::string_view k(raw);
            if (!k.ends_with(".npy")) {
                throw Unsupported("ZIP member is not NPY");
            }
            k.remove_suffix(4);
            name_check(k);
            total += limits.check(k.size(), 1, limits.header - total);
            valid(seen.insert(k).second);
            if (!wanted) {
                names.emplace_back(k);
            } else if (k == *wanted) {
                selected = size_t(i);
            }
        }
    }
};

tensor::Tensor unpack(const Directory &d, size_t id, const Limits &limits) {
    zip_stat_t st{};

    valid(zip_stat_index(d.file.get(), id, 0, &st) == 0 && (st.valid & ZIP_STAT_SIZE));
    // Reject oversized members before opening the decompressor.
    if (st.size > limits.decoded && st.size - limits.decoded > limits.header &&
        st.size - limits.decoded - limits.header > 12) {
        throw std::length_error("NPZ member exceeds decoded limit");
    }
    const auto size = limits.check(st.size, 1, limits.encoded);
    std::unique_ptr<zip_file_t, decltype(&zip_fclose)> member(zip_fopen_index(d.file.get(), id, 0),
                                                              zip_fclose);
    valid(bool(member));
    auto read = [&](std::span<std::byte> bytes) {
        while (!bytes.empty()) {
            limits.checkpoint();
            auto n = zip_fread(member.get(), bytes.data(), std::min<size_t>(65536, bytes.size()));
            valid(n > 0);
            bytes = bytes.subspan(size_t(n));
        }
    };
    auto result = detail::stream_npy(size, read, limits);
    // Reading through EOF also surfaces a deferred CRC failure.
    char extra;
    valid(zip_fread(member.get(), &extra, 1) == 0);
    return result;
}

} // namespace

std::vector<std::string> members(io::Reader reader, const Limits &limits) {
    return Directory(reader, limits).names;
}

tensor::Tensor npz(io::Reader reader, std::string_view name, const Limits &limits) {
    Directory d(reader, limits, name);
    if (!d.selected) {
        throw std::out_of_range("Unknown NPZ member");
    }
    return unpack(d, *d.selected, limits);
}

Arrays read_npz(io::Reader reader, const Limits &limits) {
    Directory d(reader, limits);
    Arrays result;
    auto rest = limits;
    for (size_t i = 0; i < d.names.size(); ++i) {
        auto data = unpack(d, i, rest);
        rest.decoded -= data.read().storage().size();
        result.emplace(std::move(d.names[i]), std::move(data));
    }
    return result;
}

Bytes encode_npz(std::span<const NamedArray> arrays, const Limits &limits) {
    limits.check(arrays.size(), 1, limits.records);
    if (arrays.empty()) {
        throw std::invalid_argument("Empty NPZ");
    }
    Source src(zip_source_buffer_create(nullptr, 0, 0, nullptr), zip_source_free);
    std::vector<Bytes> payloads;
    valid(bool(src));
    zip_source_keep(src.get());
    Source result(src.get(), zip_source_free);
    auto file = open(src, ZIP_CREATE | ZIP_TRUNCATE);
    size_t used = 0;
    for (auto &entry : arrays) {
        name_check(entry.name);
        auto part = limits;
        part.encoded -= used;
        auto &bytes = payloads.emplace_back(encode_npy(entry.values, part));
        used += bytes.size();
        Source data(zip_source_buffer(file.get(), bytes.data(), bytes.size(), 0), zip_source_free);
        valid(data && zip_file_add(file.get(), (entry.name + ".npy").c_str(), data.get(),
                                   ZIP_FL_ENC_UTF_8) >= 0);
        data.release();
    }
    static const auto finalize = archive_finalizer();
    valid(finalize(file.get()) == 0);
    file.release();
    zip_stat_t st{};
    valid(zip_source_stat(result.get(), &st) == 0);
    Bytes bytes(limits.check(st.size, 1, limits.encoded));
    valid(zip_source_open(result.get()) == 0);
    auto n = zip_source_read(result.get(), bytes.data(), bytes.size());
    valid(zip_source_close(result.get()) == 0 && n >= 0 && size_t(n) == bytes.size());
    return bytes;
}

} // namespace didpix::media
