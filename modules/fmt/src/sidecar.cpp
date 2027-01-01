#include <didpix/fmt/sidecar.hpp>
#include <rapidjson/writer.h>
#include <algorithm>
#include <array>
#include <limits>

namespace didpix::fmt::sidecar {
namespace {
constexpr size_t chunk_size = 8192;

// Stream the same canonical representation into a file or a byte comparator.
// No JSON document tree or second full-size serialized sidecar is needed.
struct Chunks {
    using Ch = char;
    const io::Sink &sink;
    std::array<char, chunk_size> bytes;
    std::stop_token stop;
    size_t used = 0;

    // RapidJSON finishes each object separately. Keep partial chunks across
    // record boundaries and drain explicitly at the end of the stream.
    void Flush() {}

    void drain() {
        if (used) {
            if (stop.stop_requested()) {
                throw data::Cancelled();
            }
            sink(std::as_bytes(std::span(bytes).first(used)));
            used = 0;
        }
    }

    void Put(char c) {
        bytes[used++] = c;
        if (used == bytes.size()) {
            drain();
        }
    }
};

using Json = rapidjson::Writer<Chunks, rapidjson::UTF8<>, rapidjson::UTF8<>,
                               rapidjson::CrtAllocator, rapidjson::kWriteValidateEncodingFlag>;

void text(Json &out, std::string_view value) {
    if (value.size() > std::numeric_limits<rapidjson::SizeType>::max() ||
        !out.String(value.empty() ? "" : value.data(),
                    static_cast<rapidjson::SizeType>(value.size()))) {
        throw std::invalid_argument("Invalid UTF-8 identity field");
    }
}

void number(Json &out, std::optional<uint64_t> value) {
    if (value) {
        out.Uint64(*value);
    } else {
        out.Null();
    }
}

void version(Json &out, data::Version value) {
    out.StartArray();
    out.Uint64(value.id);
    out.Uint64(value.revision);
    out.EndArray();
}

void manifest(Json &out, const View &request) {
    const auto &sample = request.sample;
    const auto &key = request.key;
    const auto &profile = key.target;
    out.Key("path");
    text(out, request.path);
    out.Key("image");
    out.Uint64(request.image);
    out.Key("sample");
    out.StartArray();
    out.Uint64(sample.key.dataset);
    out.Uint64(sample.key.id);
    out.Uint64(sample.revision);
    out.EndArray();
    out.Key("profile");
    out.StartArray();
    for (auto part :
         {&profile.family, &profile.version, &profile.dialect, &profile.modality, &profile.task}) {
        text(out, *part);
    }
    out.EndArray();
    out.Key("source");
    version(out, key.source);
    out.Key("selection");
    version(out, key.selection);
    out.Key("mapping");
    version(out, key.mapping);
    out.Key("resources");
    version(out, key.resources);
    out.Key("prepared");
    version(out, key.prepared);
    out.Key("settings");
    text(out, key.settings);
    out.Key("sidecars");
    out.StartArray();
    for (auto item : key.sidecars) {
        version(out, item);
    }
    out.EndArray();
}

void record(Chunks &stream, const View &identity) {
    Json out(stream);
    out.StartObject();
    out.Key("version");
    out.Uint(1);
    manifest(out, identity);
    out.Key("file");
    text(out, identity.file);
    out.Key("width");
    out.Uint(identity.width);
    out.Key("height");
    out.Uint(identity.height);
    out.Key("license");
    number(out, identity.license);
    out.Key("attributes");
    out.StartArray();
    for (const auto &field : identity.attributes) {
        out.StartArray();
        text(out, field.name);
        text(out, field.json);
        out.EndArray();
    }
    out.EndArray();
    out.Key("rows");
    out.StartArray();
    for (const auto &row : identity.rows) {
        out.StartArray();
        out.Uint64(row.object.id);
        out.Uint64(row.object.version);
        out.Uint64(row.source);
        number(out, row.target);
        number(out, row.index);
        out.EndArray();
    }
    out.EndArray();
    out.EndObject();
}

template <class Produce>
bool compare(io::Reader reader, std::stop_token stop, const Produce &produce) {
    std::array<std::byte, chunk_size> storage;
    bool equal = true;
    produce([&](auto bytes) {
        if (!equal || reader.remaining() < bytes.size()) {
            equal = false;
            return;
        }
        auto chunk = std::span(storage).first(bytes.size());
        reader.exact(chunk, stop);
        equal = std::ranges::equal(chunk, bytes);
    });
    return equal && !reader.remaining();
}

} // namespace

void write(const View &identity, const io::Sink &sink, std::stop_token stop) {
    if (!sink) {
        throw std::invalid_argument("Missing identity sink");
    }
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
    Chunks stream{sink, {}, stop};
    record(stream, identity);
    stream.drain();
}

bool matches(const View &identity, io::Reader reader, std::stop_token stop) {
    return compare(reader, stop, [&](const io::Sink &sink) { write(identity, sink, stop); });
}

void write_manifest(size_t count, const EntryAt &entry, const io::Sink &sink,
                    std::stop_token stop) {
    if (!entry || !sink) {
        throw std::invalid_argument("Missing identity provider or sink");
    }
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
    Chunks stream{sink, {}, stop};
    for (size_t i = 0; i < count; ++i) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        record(stream, entry(i));
        stream.Put('\n');
    }
    stream.drain();
}

bool matches_manifest(size_t count, const EntryAt &entry, io::Reader reader, std::stop_token stop) {
    return compare(reader, stop,
                   [&](const io::Sink &sink) { write_manifest(count, entry, sink, stop); });
}

} // namespace didpix::fmt::sidecar
