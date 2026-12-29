#include "labelme.hpp"
#include <rapidjson/document.h>
#include <rapidjson/memorystream.h>
#include <rapidjson/writer.h>
#include <rapidjson/stringbuffer.h>
#include <algorithm>
#include <set>
namespace didpix::fmt::labelme {
namespace {
using namespace detail;
namespace rj = rapidjson;
using Json = rj::Value;
using View = std::string_view;
/// Build a single bounded annotation document. Guard key uniqueness and
/// depth during SAX delivery so even ignored extensions obey the policy.
struct Guard {
    rj::Document &out;
    const Limits &l;
    std::vector<std::set<std::string, std::less<>>> keys = {};
    size_t values = 0;
    void count() {
        limit(values >= l.values);
        if (!(values++ % 2048)) {
            poll(l);
        }
    }
    void enter() {
        count();
        limit(keys.size() >= std::min(l.depth, size_t(128)));
        keys.emplace_back();
    }
    bool StartObject() {
        enter();
        return out.StartObject();
    }
    bool EndObject(unsigned n) {
        keys.pop_back();
        return out.EndObject(n);
    }
    bool StartArray() {
        enter();
        return out.StartArray();
    }
    bool EndArray(unsigned n) {
        keys.pop_back();
        return out.EndArray(n);
    }
    bool Key(const char *p, unsigned n, bool copy) {
        limit(n > l.text);
        if (!keys.back().emplace(p, n).second) {
            throw Invalid("duplicate key");
        }
        return out.Key(p, n, copy);
    }
    bool String(const char *p, unsigned n, bool copy) {
        count();
        return out.String(p, n, copy);
    }
    bool RawNumber(const char *, unsigned, bool) { return false; }
    bool Int(int n) {
        count();
        return out.Int(n);
    }
    bool Uint(unsigned n) {
        count();
        return out.Uint(n);
    }
    bool Uint64(uint64_t n) {
        count();
        return out.Uint64(n);
    }
    bool Int64(int64_t n) {
        count();
        return out.Int64(n);
    }
    bool Double(double n) {
        count();
        return out.Double(n);
    }
    bool Bool(bool b) {
        count();
        return out.Bool(b);
    }
    bool Null() {
        count();
        return out.Null();
    }
};
rj::Document parse(View text, const Limits &l) {
    poll(l);
    limit(text.size() > l.bytes);
    if (text.empty() || text.find('\0') != text.npos) {
        throw Invalid("JSON");
    }
    rj::Document doc;
    auto generator = [&](rj::Document &target) {
        rj::MemoryStream input(text.data(), text.size());
        Guard guard{target, l};
        rj::Reader parser;
        auto status = parser.Parse<rj::kParseValidateEncodingFlag | rj::kParseFullPrecisionFlag>(
            input, guard);
        if (!status) {
            throw Invalid("JSON", {}, status.Offset());
        }
        return true;
    };
    doc.Populate(generator);
    return doc;
}
rj::Document parse(io::Reader input, const Limits &l) {
    poll(l);
    if (auto bytes = input.borrowed()) {
        if (bytes->empty()) {
            throw Invalid("empty input");
        }
        return parse(View(reinterpret_cast<const char *>(bytes->data()), bytes->size()), l);
    }
    auto data = input.take(input.remaining(), l.bytes, l.stop);
    if (data.empty()) {
        throw Invalid("empty input");
    }
    return parse(View(reinterpret_cast<const char *>(data.data()), data.size()), l);
}
struct Parser {
    const Limits &l;
    size_t bytes = l.binary, points = l.points, extras = l.extensions;
    std::optional<size_t> row = {};
    [[noreturn]] void fail(const char *field) const { throw Invalid(field, row); }
    const Json &field(const Json &obj, const char *key) const {
        if (!obj.IsObject() || !obj.HasMember(key)) {
            fail(key);
        }
        return obj[key];
    }
    View text(const Json &v, const char *key) const {
        if (!v.IsString()) {
            fail(key);
        }
        limit(v.GetStringLength() > l.text);
        return {v.GetString(), v.GetStringLength()};
    }
    unsigned dimension(const Json &obj, const char *key) const {
        auto &v = field(obj, key);
        if (!v.IsUint() || !v.GetUint()) {
            fail(key);
        }
        return v.GetUint();
    }
    Field<Bytes> blob(const Json &obj, const char *key) {
        if (!obj.HasMember(key)) {
            return {};
        }
        auto &v = obj[key];
        if (v.IsNull()) {
            return nullptr;
        }
        if (!v.IsString() || !v.GetStringLength()) {
            fail(key);
        }
        try {
            return binary({v.GetString(), v.GetStringLength()}, bytes, l);
        } catch (const Invalid &) {
            fail(key);
        }
    }
    Flags flags(const Json &obj) {
        Flags out;
        if (!obj.HasMember("flags")) {
            return out;
        }
        auto &v = obj["flags"];
        if (!v.IsObject()) {
            fail("flags");
        }
        for (auto &f : v.GetObject()) {
            if (!f.value.IsBool()) {
                fail("flags");
            }
            out.emplace_back(text(f.name, "flag"), f.value.GetBool());
        }
        return out;
    }
    Extra extra(const Json &obj, std::initializer_list<View> known) {
        Extra out;
        for (auto &f : obj.GetObject()) {
            auto name = text(f.name, "key");
            if (std::ranges::find(known, name) != known.end()) {
                continue;
            }
            limit(name.size() > extras);
            extras -= name.size();
            rj::StringBuffer s;
            rj::Writer<rj::StringBuffer> writer(s);
            if (!f.value.Accept(writer)) {
                fail("extension");
            }
            limit(s.GetSize() > extras);
            extras -= s.GetSize();
            out.emplace_back(name, std::string(s.GetString(), s.GetSize()));
        }
        return out;
    }
    Shape shape(const Json &obj) {
        Shape s{Kind::polygon, std::string(text(field(obj, "label"), "label")), {}};
        if (obj.HasMember("shape_type")) {
            auto k = text(obj["shape_type"], "shape_type");
            auto i = std::ranges::find(kinds, k);
            if (i == kinds.end()) {
                fail("shape_type");
            }
            s.kind = Kind(i - kinds.begin());
        }
        auto &coords = field(obj, "points");
        if (!coords.IsArray()) {
            fail("points");
        }
        limit(coords.Size() > points);
        points -= coords.Size();
        s.points.reserve(coords.Size());
        for (auto &v : coords.GetArray()) {
            if (!(s.points.size() % 2048)) {
                poll(l);
            }
            if (!v.IsArray() || v.Size() != 2 || !v[0].IsNumber() || !v[1].IsNumber()) {
                fail("points");
            }
            s.points.push_back({v[0].GetDouble(), v[1].GetDouble()});
        }
        if (obj.HasMember("description")) {
            auto &desc = obj["description"];
            if (desc.IsNull()) {
                s.description = nullptr;
            } else {
                s.description = std::string(text(desc, "description"));
            }
        }
        if (obj.HasMember("group_id")) {
            auto &id = obj["group_id"];
            if (id.IsNull()) {
                s.group = nullptr;
            } else if (id.IsInt64()) {
                s.group = id.GetInt64();
            } else {
                s.group = std::string(text(id, "group_id"));
            }
        }
        s.mask = blob(obj, "mask");
        s.flags = flags(obj);
        s.extra = extra(
            obj, {"shape_type", "points", "description", "label", "flags", "group_id", "mask"});
        return s;
    }
    Document document(const Json &root) {
        if (text(field(root, "version"), "version") != version) {
            fail("version");
        }
        Document d{std::string(text(field(root, "imagePath"), "imagePath")),
                   {dimension(root, "imageWidth"), dimension(root, "imageHeight")}};
        d.image = blob(root, "imageData");
        d.flags = flags(root);
        d.extra = extra(root, {"version", "imageWidth", "imageHeight", "imageData", "imagePath",
                               "shapes", "flags"});
        auto &a = field(root, "shapes");
        if (!a.IsArray()) {
            fail("shapes");
        }
        limit(a.Size() > l.shapes);
        d.shapes.reserve(a.Size());
        for (auto &v : a.GetArray()) {
            poll(l);
            row = d.shapes.size();
            d.shapes.push_back(shape(v));
        }
        validate(d, l);
        return d;
    }
};
} // namespace
void detail::extension(std::string_view raw, const Limits &l) {
    (void)parse(raw, l);
}
Document read(io::Reader input, const Limits &l) {
    return Parser{l}.document(parse(input, l));
}
Evidence probe(io::Reader r, ResourceKey source, const Limits &l) {
    auto signal = Signal::missing;
    if (r.remaining() && r.remaining() <= l.bytes) {
        try {
            auto doc = parse(r, l);
            if (!doc.IsObject() ||
                (doc.HasMember("version") &&
                 (!doc["version"].IsString() ||
                  View(doc["version"].GetString(), doc["version"].GetStringLength()) != version))) {
                signal = Signal::contradicts;
            } else if (doc.HasMember("version") && doc.HasMember("imagePath") &&
                       doc.HasMember("shapes") && doc["shapes"].IsArray()) {
                signal = Signal::structure;
            }
        } catch (const Invalid &) {
            signal = Signal::contradicts;
        }
    }
    return {profile().key, signal, source.id, 0, "LabelMe version, image path and shape table"};
}
} // namespace didpix::fmt::labelme
