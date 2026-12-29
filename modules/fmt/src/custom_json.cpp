#include "custom.hpp"
#include "json.hpp"
#include <algorithm>
namespace didpix::fmt::custom::detail {
namespace {
namespace j = didpix::fmt::json;
using Json = j::Value;
using Doc = j::Doc;
j::Limits limits(const Limits &l) {
    return {l.document, l.depth, l.values, l.field, l.stop};
}
Cell sequence(const Json &v, Type type) {
    if (!v.IsArray()) {
        throw Invalid("expected array");
    }
    if (type == Type::numbers) {
        Numbers out;
        out.reserve(v.Size());
        for (auto &n : v.GetArray()) {
            if (!n.IsNumber()) {
                throw Invalid("expected number");
            }
            out.push_back(n.GetDouble());
        }
        return out;
    }
    Strings out;
    out.reserve(v.Size());
    for (auto &item : v.GetArray()) {
        out.emplace_back(j::text(item));
    }
    return out;
}
Cell decode(const Json *v, const Field &f, const Spec &s, size_t row) {
    if (!v) {
        return Presence::absent;
    }
    if (v->IsNull()) {
        return Presence::null;
    }
    if (v->IsString() && j::text(*v) == s.unknown) {
        return Presence::unknown;
    }
    switch (f.type) {
    case Type::text:
        if (v->IsString()) {
            return std::string(j::text(*v));
        }
        break;
    case Type::boolean:
        if (v->IsBool()) {
            return v->GetBool();
        }
        break;
    case Type::integer:
        if (v->IsInt64()) {
            return v->GetInt64();
        }
        break;
    case Type::id:
        if (v->IsUint64()) {
            return v->GetUint64();
        }
        break;
    case Type::real:
        if (v->IsNumber()) {
            return v->GetDouble();
        }
        break;
    default:
        return sequence(*v, f.type);
    }
    throw Invalid(f.name, row);
}
void row(const Json &v, Scan &scan) {
    limit(scan.count >= scan.l.rows);
    if (!v.IsObject()) {
        throw Invalid("row object", scan.count);
    }
    Row r;
    auto &p = scan.p;
    r.cells.reserve(p.spec.fields.size());
    for (size_t i = 0; i < p.inputs.size(); ++i) {
        r.cells.push_back(decode(p.inputs[i].Get(v), p.spec.fields[i], p.spec, scan.count));
    }
    if (p.spec.retain) {
        r.original = j::dump(v);
    }
    scan.add(std::move(r));
}
Json string(Text s, Doc::AllocatorType &a) {
    limit(s.size() > UINT32_MAX);
    return Json(s.data(), rapidjson::SizeType(s.size()), a);
}
Json encode(const Cell &c, Doc::AllocatorType &a, Text unknown) {
    if (auto p = std::get_if<Presence>(&c)) {
        if (*p == Presence::unknown) {
            return string(unknown, a);
        }
        return Json{};
    }
    if (auto v = std::get_if<bool>(&c)) {
        return Json(*v);
    }
    if (auto v = std::get_if<int64_t>(&c)) {
        return Json(*v);
    }
    if (auto v = std::get_if<uint64_t>(&c)) {
        return Json(*v);
    }
    if (auto v = std::get_if<double>(&c)) {
        return Json(*v);
    }
    if (auto v = std::get_if<std::string>(&c)) {
        if (*v == unknown) {
            throw Invalid("unknown token collision");
        }
        return string(*v, a);
    }
    Json array(rapidjson::kArrayType);
    if (auto labels = std::get_if<Strings>(&c)) {
        for (auto &s : *labels) {
            array.PushBack(string(s, a), a);
        }
    } else {
        for (double n : std::get<Numbers>(c)) {
            array.PushBack(n, a);
        }
    }
    return array;
}
/// Never let an automatic pointer creation coerce an existing extension
/// object into an array, discard a scalar, or renumber retained array items.
void compatible(Json &v, const rapidjson::Pointer &path) {
    auto node = &v;
    for (size_t i = 0; i < path.GetTokenCount(); ++i) {
        auto &t = path.GetTokens()[i];
        if (node->IsObject()) {
            auto it = node->FindMember(rapidjson::StringRef(t.name, t.length));
            if (it == node->MemberEnd()) {
                return;
            }
            node = &it->value;
        } else if (node->IsArray() && t.index != rapidjson::kPointerInvalidIndex) {
            if (t.index >= node->Size()) {
                return;
            }
            node = &(*node)[t.index];
        } else {
            throw Invalid("incompatible destination parent");
        }
    }
}
std::string render(const Row &r, const Program &p, const Limits &l) {
    Doc d;
    if (r.original.empty()) {
        d.SetObject();
    } else {
        d = j::parse(r.original, limits(l));
    }
    if (!d.IsObject()) {
        throw Invalid("retained row");
    }
    for (size_t i = 0; i < r.cells.size(); ++i) {
        auto &f = p.spec.fields[i];
        auto &input = p.inputs[i];
        auto &output = p.outputs[i];
        bool missing = std::get_if<Presence>(&r.cells[i]) &&
                       std::get<Presence>(r.cells[i]) == Presence::absent;
        if (target(f) != f.input && output.Get(d)) {
            throw Invalid("retained destination collision");
        }
        if ((missing || target(f) != f.input) && input.Get(d)) {
            if (input.GetTokens()[input.GetTokenCount() - 1].index !=
                rapidjson::kPointerInvalidIndex) {
                throw Invalid("array element deletion");
            }
            input.Erase(d);
        }
        if (missing) {
            continue;
        }
        compatible(d, output);
        auto v = encode(r.cells[i], d.GetAllocator(), p.spec.unknown);
        output.Set(d, v);
    }
    auto text = j::dump(d);
    limit(text.size() > l.document);
    return text;
}
} // namespace
Cell parse_array(Text text, Type type, const Limits &l) {
    return sequence(j::parse(text, limits(l)), type);
}
std::string array(const Cell &c) {
    Doc d;
    return j::dump(encode(c, d.GetAllocator(), {}));
}
void json(io::Reader input, Scan &scan) {
    auto &l = scan.l;
    if (scan.p.spec.format == Format::json) {
        if (!input.remaining()) {
            throw Invalid("empty document");
        }
        auto data = input.take(input.remaining(), l.document, l.stop);
        auto d =
            j::parse(Text(reinterpret_cast<const char *>(data.data()), data.size()), limits(l));
        if (!d.IsArray()) {
            throw Invalid("row array");
        }
        limit(d.Size() > l.rows);
        for (auto &item : d.GetArray()) {
            row(item, scan);
        }
        return;
    }
    std::vector<std::byte> chunk(std::min<size_t>(l.chunk, 65536));
    std::string line;
    auto consume = [&] {
        if (line.empty()) {
            throw Invalid("empty JSON line", scan.count);
        }
        row(j::parse(line, limits(l)), scan);
        line.clear();
    };
    while (input.remaining()) {
        auto n = input.read(chunk, l.stop);
        Text data(reinterpret_cast<const char *>(chunk.data()), n);
        while (!data.empty()) {
            auto end = data.find('\n');
            auto part = data.substr(0, end);
            limit(part.size() > l.document - line.size());
            line += part;
            if (end == data.npos) {
                break;
            }
            consume();
            data.remove_prefix(end + 1);
        }
    }
    if (!line.empty()) {
        consume();
    }
}
uint64_t json(std::span<const Row> rows, Destination dest) {
    auto &l = dest.l;
    bool lines = dest.p.spec.format == Format::jsonl;
    uint64_t bytes = 0;
    auto add = [&](Text s) {
        auto maximum = lines ? l.bytes : std::min<uint64_t>(l.bytes, l.document);
        limit(s.size() > maximum - bytes);
        while (!s.empty()) {
            poll(l);
            auto piece = s.substr(0, l.chunk);
            if (dest.sink) {
                dest.sink(std::as_bytes(std::span(piece)));
            }
            bytes += piece.size();
            if (dest.accepted) {
                *dest.accepted = bytes;
            }
            s.remove_prefix(piece.size());
        }
    };
    if (!lines) {
        add("[");
    }
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!lines && i) {
            add(",");
        }
        add(render(rows[i], dest.p, l));
        if (lines) {
            add("\n");
        }
    }
    if (!lines) {
        add("]");
    }
    return bytes;
}
} // namespace didpix::fmt::custom::detail
