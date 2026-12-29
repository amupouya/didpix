#include "labelme.hpp"
#include <rapidjson/document.h>
#include <rapidjson/memorystream.h>
#include <rapidjson/writer.h>
#include <rapidjson/stringbuffer.h>
#include <algorithm>
#include <set>

namespace didpix::fmt::labelme {

namespace {

using detail::limit;
using detail::poll;
namespace rj = rapidjson;
using Json = rj::Value;
using View = std::string_view;

// Check key uniqueness and depth during SAX delivery so ignored extensions
// obey the same limits as recognized fields.
struct Guard {
    rj::Document &out;
    const Limits &limits;
    // One entry per open container. Stacks for sibling objects must never share keys.
    std::vector<std::set<std::string, std::less<>>> keys = {};
    size_t values = 0;

    void count_value() {
        limit(values >= limits.values);
        if (values % 2048 == 0) {
            poll(limits);
        }
        ++values;
    }

    void enter_container() {
        count_value();
        limit(keys.size() >= std::min(limits.depth, size_t(128)));
        keys.emplace_back();
    }

    bool StartObject() {
        enter_container();
        return out.StartObject();
    }

    bool EndObject(unsigned n) {
        keys.pop_back();
        return out.EndObject(n);
    }

    bool StartArray() {
        enter_container();
        return out.StartArray();
    }

    bool EndArray(unsigned n) {
        keys.pop_back();
        return out.EndArray(n);
    }

    bool Key(const char *p, unsigned n, bool copy) {
        limit(n > limits.text);
        if (!keys.back().emplace(p, n).second) {
            throw Invalid("duplicate key");
        }
        return out.Key(p, n, copy);
    }

    bool String(const char *p, unsigned n, bool copy) {
        count_value();
        return out.String(p, n, copy);
    }

    // The parser delivers typed numbers. Reject raw tokens to keep value counts exact.
    bool RawNumber(const char *, unsigned, bool) { return false; }

    bool Int(int n) {
        count_value();
        return out.Int(n);
    }

    bool Uint(unsigned n) {
        count_value();
        return out.Uint(n);
    }

    bool Uint64(uint64_t n) {
        count_value();
        return out.Uint64(n);
    }

    bool Int64(int64_t n) {
        count_value();
        return out.Int64(n);
    }

    bool Double(double n) {
        count_value();
        return out.Double(n);
    }

    bool Bool(bool b) {
        count_value();
        return out.Bool(b);
    }

    bool Null() {
        count_value();
        return out.Null();
    }
};

rj::Document parse(View text, const Limits &limits) {
    poll(limits);
    limit(text.size() > limits.bytes);
    if (text.empty() || text.find('\0') != text.npos) {
        throw Invalid("JSON");
    }
    rj::Document doc;
    auto generator = [&](rj::Document &target) {
        rj::MemoryStream input(text.data(), text.size());
        Guard guard{target, limits};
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

rj::Document parse(io::Reader input, const Limits &limits) {
    poll(limits);
    if (!input.remaining()) {
        throw Invalid("empty input");
    }

    // RapidJSON copies strings into its document. Only file-backed readers
    // need a temporary buffer for the duration of this parse.
    auto parse_bytes = [&](std::span<const std::byte> bytes) {
        return parse(View(reinterpret_cast<const char *>(bytes.data()), bytes.size()), limits);
    };
    if (auto bytes = input.borrowed()) {
        return parse_bytes(*bytes);
    }
    const auto bytes = input.take(input.remaining(), limits.bytes, limits.stop);
    return parse_bytes(bytes);
}

// Budgets span the entire document. A long list of small shapes must obey
// the same aggregate limits as one large polygon or embedded mask.
struct Parser {
    const Limits &limits;
    size_t binary_left = limits.binary;
    size_t points_left = limits.points;
    size_t extra_left = limits.extensions;
    std::optional<size_t> row = {};

    [[noreturn]] void fail(const char *field) const { throw Invalid(field, row); }

    const Json &required(const Json &object, const char *key) const {
        if (!object.IsObject()) {
            fail(key);
        }
        const auto member = object.FindMember(key);
        if (member == object.MemberEnd()) {
            fail(key);
        }
        return member->value;
    }

    View text(const Json &value, const char *key) const {
        if (!value.IsString()) {
            fail(key);
        }
        limit(value.GetStringLength() > limits.text);
        return {value.GetString(), value.GetStringLength()};
    }

    unsigned dimension(const Json &object, const char *key) const {
        const auto &value = required(object, key);
        if (!value.IsUint() || !value.GetUint()) {
            fail(key);
        }
        return value.GetUint();
    }

    Field<Bytes> blob(const Json &object, const char *key) {
        const auto member = object.FindMember(key);
        if (member == object.MemberEnd()) {
            return {};
        }
        const auto &value = member->value;
        if (value.IsNull()) {
            return nullptr;
        }
        if (!value.IsString() || value.GetStringLength() == 0) {
            fail(key);
        }

        // Encoded image data can exceed the text-field limit. Charge its
        // decoded bytes to the shared binary budget instead.
        try {
            return detail::binary({value.GetString(), value.GetStringLength()}, binary_left,
                                  limits);
        } catch (const Invalid &) {
            fail(key);
        }
    }

    Flags flags(const Json &object) const {
        const auto member = object.FindMember("flags");
        if (member == object.MemberEnd()) {
            return {};
        }
        const auto &value = member->value;
        if (!value.IsObject()) {
            fail("flags");
        }

        Flags result;
        result.reserve(value.MemberCount());
        for (const auto &flag : value.GetObject()) {
            if (!flag.value.IsBool()) {
                fail("flags");
            }
            result.emplace_back(text(flag.name, "flag"), flag.value.GetBool());
        }
        return result;
    }

    Extra extra(const Json &object, std::initializer_list<View> known) {
        Extra result;
        for (const auto &member : object.GetObject()) {
            const auto name = text(member.name, "key");
            if (std::ranges::find(known, name) != known.end()) {
                continue;
            }

            // Preserve each extension as a JSON value, including nested
            // objects, arrays and null. Both its key and payload use space.
            limit(name.size() > extra_left);
            extra_left -= name.size();
            rj::StringBuffer buffer;
            rj::Writer<rj::StringBuffer> writer(buffer);
            if (!member.value.Accept(writer)) {
                fail("extension");
            }
            limit(buffer.GetSize() > extra_left);
            extra_left -= buffer.GetSize();
            result.emplace_back(name, std::string(buffer.GetString(), buffer.GetSize()));
        }
        return result;
    }

    Kind kind(const Json &object) const {
        const auto member = object.FindMember("shape_type");
        if (member == object.MemberEnd()) {
            return Kind::polygon;
        }
        const auto name = text(member->value, "shape_type");
        const auto found = std::ranges::find(detail::kinds, name);
        if (found == detail::kinds.end()) {
            fail("shape_type");
        }
        return static_cast<Kind>(found - detail::kinds.begin());
    }

    std::vector<geo::Point2> points(const Json &coords) {
        if (!coords.IsArray()) {
            fail("points");
        }
        limit(coords.Size() > points_left);
        points_left -= coords.Size();

        std::vector<geo::Point2> result;
        result.reserve(coords.Size());
        for (const auto &pair : coords.GetArray()) {
            if (result.size() % 2048 == 0) {
                poll(limits);
            }
            if (!pair.IsArray() || pair.Size() != 2 || !pair[0].IsNumber() || !pair[1].IsNumber()) {
                fail("points");
            }
            result.push_back({pair[0].GetDouble(), pair[1].GetDouble()});
        }
        return result;
    }

    Field<std::string> description(const Json &object) const {
        const auto member = object.FindMember("description");
        if (member == object.MemberEnd()) {
            return {};
        }
        if (member->value.IsNull()) {
            return nullptr;
        }
        return std::string(text(member->value, "description"));
    }

    // Numeric and textual group IDs occupy different namespaces. A missing
    // field also needs to survive export independently of an explicit null.
    Group group(const Json &object) const {
        const auto member = object.FindMember("group_id");
        if (member == object.MemberEnd()) {
            return {};
        }
        const auto &id = member->value;
        if (id.IsNull()) {
            return nullptr;
        }
        if (id.IsInt64()) {
            return id.GetInt64();
        }
        return std::string(text(id, "group_id"));
    }

    Shape shape(const Json &object) {
        const auto label = text(required(object, "label"), "label");
        Shape result{kind(object), std::string(label), points(required(object, "points"))};
        result.description = description(object);
        result.group = group(object);
        result.mask = blob(object, "mask");
        result.flags = flags(object);
        result.extra = extra(
            object, {"shape_type", "points", "description", "label", "flags", "group_id", "mask"});
        return result;
    }

    Document document(const Json &root) {
        if (text(required(root, "version"), "version") != version) {
            fail("version");
        }
        const auto path = text(required(root, "imagePath"), "imagePath");
        Document result{std::string(path),
                        {dimension(root, "imageWidth"), dimension(root, "imageHeight")}};
        result.image = blob(root, "imageData");
        result.flags = flags(root);
        result.extra = extra(root, {"version", "imageWidth", "imageHeight", "imageData",
                                    "imagePath", "shapes", "flags"});

        const auto &shapes = required(root, "shapes");
        if (!shapes.IsArray()) {
            fail("shapes");
        }
        limit(shapes.Size() > limits.shapes);
        result.shapes.reserve(shapes.Size());
        for (const auto &item : shapes.GetArray()) {
            poll(limits);
            row = result.shapes.size();
            result.shapes.push_back(shape(item));
        }
        detail::validate(result, limits);
        return result;
    }
};

Signal inspect(const Json &root) {
    if (!root.IsObject()) {
        return Signal::contradicts;
    }
    const auto revision = root.FindMember("version");
    if (revision == root.MemberEnd()) {
        return Signal::missing;
    }
    const auto &value = revision->value;
    if (!value.IsString() || View(value.GetString(), value.GetStringLength()) != version) {
        return Signal::contradicts;
    }
    const auto shapes = root.FindMember("shapes");
    if (root.HasMember("imagePath") && shapes != root.MemberEnd() && shapes->value.IsArray()) {
        return Signal::structure;
    }
    return Signal::missing;
}

} // namespace

void detail::extension(std::string_view raw, const Limits &limits) {
    (void)parse(raw, limits);
}

Document read(io::Reader input, const Limits &limits) {
    return Parser{limits}.document(parse(input, limits));
}

Evidence probe(io::Reader input, ResourceKey source, const Limits &limits) {
    auto signal = Signal::missing;
    if (input.remaining() && input.remaining() <= limits.bytes) {
        try {
            signal = inspect(parse(input, limits));
        } catch (const Invalid &) {
            signal = Signal::contradicts;
        }
    }
    return {profile().key, signal, source.id, 0, "LabelMe version, image path and shape table"};
}

} // namespace didpix::fmt::labelme
