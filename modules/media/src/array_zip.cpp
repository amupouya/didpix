#include <didpix/media/array.hpp>
#include <zip.h>
#include <memory>
#include <set>
#include <algorithm>

namespace didpix::media {
namespace {
using Archive = std::unique_ptr<zip_t, decltype(&zip_discard)>;
using Source = std::unique_ptr<zip_source_t, decltype(&zip_source_free)>;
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
    Directory(io::Reader r, const Limits &l) : input(r, l) {
        auto bytes = input.bytes();
        Source source(zip_source_buffer_create(bytes.data(), bytes.size(), 0, nullptr),
                      zip_source_free);
        file = open(source, ZIP_RDONLY);
        auto count = zip_get_num_entries(file.get(), 0);
        l.check(count, 1, l.records);
        size_t total = 0;
        std::set<std::string_view> seen;
        names.reserve(count);
        for (zip_int64_t i = 0; i < count; ++i) {
            auto raw = zip_get_name(file.get(), i, 0);
            valid(raw != nullptr);
            std::string_view k(raw);
            if (!k.ends_with(".npy")) {
                throw Unsupported("ZIP member is not NPY");
            }
            k.remove_suffix(4);
            name_check(k);
            total += l.check(k.size(), 1, l.header - total);
            valid(seen.insert(k).second);
            names.emplace_back(k);
        }
    }
};
tensor::Tensor unpack(const Directory &d, size_t id, const Limits &l) {
    zip_stat_t st{};

    valid(zip_stat_index(d.file.get(), id, 0, &st) == 0 && (st.valid & ZIP_STAT_SIZE));
    // Bound even the temporary inflated NPY before allocating it.
    if (st.size > l.decoded && st.size - l.decoded > l.header &&
        st.size - l.decoded - l.header > 12) {
        throw std::length_error("NPZ member exceeds decoded limit");
    }
    Bytes bytes(l.check(st.size, 1, l.encoded));
    std::unique_ptr<zip_file_t, decltype(&zip_fclose)> member(zip_fopen_index(d.file.get(), id, 0),
                                                              zip_fclose);
    valid(bool(member));
    for (size_t i = 0; i < bytes.size();) {
        l.checkpoint();
        auto n =
            zip_fread(member.get(), bytes.data() + i, std::min<size_t>(65536, bytes.size() - i));
        valid(n > 0);
        i += n;
    }
    char extra;
    valid(zip_fread(member.get(), &extra, 1) == 0);
    return npy(io::Reader(bytes), l);
}

} // namespace
std::vector<std::string> members(io::Reader r, const Limits &l) {
    return Directory(r, l).names;
}

tensor::Tensor npz(io::Reader r, std::string_view name, const Limits &l) {
    Directory d(r, l);
    auto it = std::find(d.names.begin(), d.names.end(), name);
    if (it == d.names.end()) {
        throw std::out_of_range("Unknown NPZ member");
    }
    return unpack(d, it - d.names.begin(), l);
}

Arrays read_npz(io::Reader r, const Limits &l) {
    Directory d(r, l);
    Arrays result;
    auto rest = l;
    for (size_t i = 0; i < d.names.size(); ++i) {
        auto data = unpack(d, i, rest);
        rest.decoded -= data.read().storage().size();
        result.emplace(std::move(d.names[i]), std::move(data));
    }
    return result;
}

Bytes encode_npz(std::span<const NamedArray> arrays, const Limits &l) {
    l.check(arrays.size(), 1, l.records);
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
        auto part = l;
        part.encoded -= used;
        auto &bytes = payloads.emplace_back(encode_npy(entry.values, part));
        used += bytes.size();
        Source data(zip_source_buffer(file.get(), bytes.data(), bytes.size(), 0), zip_source_free);
        valid(data && zip_file_add(file.get(), (entry.name + ".npy").c_str(), data.get(),
                                   ZIP_FL_ENC_UTF_8) >= 0);
        data.release();
    }
    valid(zip_close(file.get()) == 0);
    file.release();
    zip_stat_t st{};
    valid(zip_source_stat(result.get(), &st) == 0);
    Bytes bytes(l.check(st.size, 1, l.encoded));
    valid(zip_source_open(result.get()) == 0);
    auto n = zip_source_read(result.get(), bytes.data(), bytes.size());
    valid(zip_source_close(result.get()) == 0 && n >= 0 && size_t(n) == bytes.size());
    return bytes;
}
} // namespace didpix::media
