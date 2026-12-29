#include "labelme.hpp"
#include <rapidjson/writer.h>
#include <algorithm>

namespace didpix::fmt::labelme::detail {

namespace {

struct Output {
    using Ch = char;
    const Limits &limits;
    const io::Sink &sink;
    uint64_t *accepted;
    std::vector<std::byte> chunk = {};
    size_t count = 0;

    void Flush() {
        if (chunk.empty()) {
            return;
        }
        poll(limits);
        sink(chunk);
        chunk.clear();
        if (accepted) {
            *accepted = count;
        }
    }

    void Put(char c) {
        if (!(count % 16384)) {
            poll(limits);
        }
        limit(count >= limits.bytes);
        ++count;
        if (!sink) {
            return;
        }
        chunk.push_back(std::byte(c));
        if (chunk.size() >= std::min<size_t>(limits.chunk, 1u << 20)) {
            Flush();
        }
    }
};

using Encoding = rapidjson::UTF8<>;
using Writer = rapidjson::Writer<Output, Encoding, Encoding, rapidjson::CrtAllocator,
                                 rapidjson::kWriteValidateEncodingFlag>;

struct Encoder {
    Output &out;
    Writer w;

    explicit Encoder(Output &o) : out(o), w(o) {}

    void text(std::string_view s) {
        limit(s.size() > UINT32_MAX);
        if (!w.String(s.data(), unsigned(s.size()))) {
            throw Invalid("UTF-8");
        }
    }

    void pairs(const Flags &flags, const Extra &extra) {
        w.Key("flags");
        w.StartObject();
        for (auto &[key, v] : flags) {
            text(key);
            w.Bool(v);
        }
        w.EndObject();
        for (auto &[key, v] : extra) {
            text(key);
            if (!w.RawValue(v.data(), v.size(), rapidjson::kObjectType)) {
                throw Invalid("extra");
            }
        }
    }

    void blob(const char *key, const Field<Bytes> &field) {
        if (!field.index()) {
            return;
        }
        w.Key(key);
        if (field.index() == 1) {
            w.Null();
            return;
        }
        auto &bytes = std::get<Bytes>(field);
        if (!out.sink) {
            // The RFC 4648 alphabet needs no JSON escapes. Count its
            // exact encoded size without materializing a second string.
            limit(bytes.size() > size_t(UINT32_MAX / 4) * 3);
            auto n = ((bytes.size() + 2) / 3) * 4;
            text("");
            limit(n > out.limits.bytes - out.count);
            out.count += n;
        } else {
            text(base64(bytes, out.limits));
        }
    }

    void shape(const Shape &s) {
        w.StartObject();
        w.Key("label");
        text(s.label);
        w.Key("shape_type");
        text(kinds[size_t(s.kind)]);
        w.Key("points");
        w.StartArray();
        for (auto p : s.points) {
            w.StartArray();
            w.Double(p.x);
            w.Double(p.y);
            w.EndArray();
        }
        w.EndArray();
        if (s.group.index()) {
            w.Key("group_id");
            if (s.group.index() == 1) {
                w.Null();
            } else if (auto n = std::get_if<int64_t>(&s.group)) {
                w.Int64(*n);
            } else {
                text(std::get<std::string>(s.group));
            }
        }
        if (s.description.index()) {
            w.Key("description");
            if (auto desc = std::get_if<std::string>(&s.description)) {
                text(*desc);
            } else {
                w.Null();
            }
        }
        blob("mask", s.mask);
        pairs(s.flags, s.extra);
        w.EndObject();
    }

    void run(const Document &d) {
        w.StartObject();
        w.Key("version");
        text(version);
        w.Key("imagePath");
        text(d.path);
        w.Key("imageWidth");
        w.Uint(d.extent.width);
        w.Key("imageHeight");
        w.Uint(d.extent.height);
        blob("imageData", d.image);
        pairs(d.flags, d.extra);
        w.Key("shapes");
        w.StartArray();
        for (auto &s : d.shapes) {
            poll(out.limits);
            shape(s);
        }
        w.EndArray();
        w.EndObject();
    }
};

} // namespace

uint64_t emit(const Document &document, const io::Sink &sink, const Limits &limits,
              uint64_t *accepted) {
    poll(limits);
    if (!limits.chunk) {
        throw std::invalid_argument("Missing output chunk size");
    }
    Output out{limits, sink, accepted};
    if (sink) {
        out.chunk.reserve(std::min<size_t>(limits.chunk, 65536));
    }
    Encoder(out).run(document);
    out.Flush();
    poll(limits);
    return out.count;
}

} // namespace didpix::fmt::labelme::detail
