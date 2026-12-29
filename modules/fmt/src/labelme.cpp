#include "labelme.hpp"
#include <simdutf.h>
#include <algorithm>
#include <cmath>
#include <set>
namespace didpix::fmt::labelme {
Invalid::Invalid(std::string path, std::optional<size_t> n, size_t pos)
    : std::invalid_argument("Invalid LabelMe " + path), field(std::move(path)), shape(n),
      offset(pos) {}
Profile profile() {
    Profile p{{"labelme", std::string(version), "json", "image", "shapes"},
              "pixels",
              "ordered continuous points and inclusive mask corners"};
    for (auto &o : p.operations) {
        o = {Status::partial,
             "Analytic circles retained as wire parameters. Image codecs supplied by caller.",
             "LabelMe v5.8.1 label_file.py and utils/shape.py",
             {"label", "shape_type", "points", "mask", "group_id", "flags", "description"},
             {"image"}};
    }
    return p;
}
namespace detail {
Bytes binary(std::string_view s, size_t &remaining, const Limits &l) {
    poll(l);
    if (s.size() % 4 || s.find_first_of("\t\n\r ") != s.npos) {
        throw Invalid("base64");
    }
    size_t n = s.size() / 4 * 3;
    auto padding = s.ends_with("==") ? 2u : s.ends_with("=") ? 1u : 0u;
    limit(n - padding > remaining);
    Bytes out(n);
    if (!n) {
        return out;
    }
    // Use full groups so padding can occur only in the last block.
    size_t consumed = 0, produced = 0;
    while (consumed < s.size()) {
        poll(l);
        auto part = s.substr(consumed, 1u << 16);
        auto result = simdutf::base64_to_binary(part.data(), part.size(),
                                                reinterpret_cast<char *>(out.data() + produced),
                                                simdutf::base64_default, simdutf::strict);
        if (result.error != simdutf::SUCCESS ||
            (consumed + part.size() < s.size() && result.count != part.size() / 4 * 3)) {
            throw Invalid("base64", {}, consumed + result.count);
        }
        produced += result.count;
        consumed += part.size();
    }
    if (produced != n - padding) {
        throw Invalid("base64");
    }
    remaining -= produced;
    out.resize(produced);
    return out;
}
std::string base64(const Bytes &data, const Limits &l) {
    limit(data.size() > l.binary || data.size() > (SIZE_MAX / 4) * 3);
    std::string out(simdutf::base64_length_from_binary(data.size()), '\0');
    size_t i = 0, at = 0;
    while (i < data.size()) {
        poll(l);
        size_t n = std::min(data.size() - i, size_t(3 * 16384));
        at += simdutf::binary_to_base64(reinterpret_cast<const char *>(data.data() + i), n,
                                        out.data() + at);
        i += n;
    }
    return out;
}
void validate(const Shape &s, mask::Shape extent, std::optional<size_t> index, const Limits &l) {
    poll(l);
    limit(s.label.size() > l.text || s.points.size() > l.points);
    if (s.label.empty() || s.kind < Kind::rectangle || s.kind > Kind::mask) {
        throw Invalid("label or shape_type", index);
    }
    const auto n = s.points.size();
    bool ok = s.kind == Kind::polygon     ? n >= 3
              : s.kind == Kind::linestrip ? n >= 2
              : s.kind == Kind::point     ? n == 1
                                          : n == 2;
    if (!ok) {
        throw Invalid("points", index);
    }
    for (size_t i = 0; i < n; ++i) {
        if (!(i % 2048)) {
            poll(l);
        }
        if (!std::isfinite(s.points[i].x) || !std::isfinite(s.points[i].y)) {
            throw Invalid("coordinates", index);
        }
    }
    if (auto p = std::get_if<std::string>(&s.description)) {
        limit(p->size() > l.text);
    }
    if (auto p = std::get_if<std::string>(&s.group)) {
        limit(p->size() > l.text);
    }
    if (s.kind == Kind::mask) {
        auto p = std::get_if<Bytes>(&s.mask);
        if (!p || p->empty()) {
            throw Invalid("mask", index);
        }
        (void)crop(s, extent);
    } else if (std::holds_alternative<Bytes>(s.mask)) {
        throw Invalid("unexpected mask", index);
    }
}
void validate(const Document &d, const Limits &l) {
    poll(l);
    limit(d.path.size() > l.text || d.shapes.size() > l.shapes);
    if (d.extent.depth != 1 || !d.extent.width || !d.extent.height) {
        throw Invalid("image dimensions");
    }
    if (!d.path.empty()) {
        (void)relative_path(d.path);
    } else if (!std::holds_alternative<Bytes>(d.image)) {
        throw Invalid("imagePath");
    }
    size_t points = l.points, bytes = l.binary, extra = l.extensions;
    auto blob = [&](const Field<Bytes> &f) {
        if (auto p = std::get_if<Bytes>(&f)) {
            if (p->empty()) {
                throw Invalid("empty embedded resource");
            }
            limit(p->size() > bytes);
            bytes -= p->size();
        }
    };
    auto fields = [&](const Flags &flags, const Extra &other,
                      std::initializer_list<std::string_view> reserved) {
        std::set<std::string_view> names;
        for (auto &f : flags) {
            limit(f.first.size() > l.text);
            if (f.first.empty() || !names.insert(f.first).second) {
                throw Invalid("flags");
            }
        }
        names.clear();
        for (auto &[key, raw] : other) {
            limit(key.size() > extra);
            extra -= key.size();
            limit(raw.size() > extra);
            extra -= raw.size();
            if (!names.insert(key).second || std::ranges::find(reserved, key) != reserved.end()) {
                throw Invalid("extension key");
            }
        }
    };
    fields(d.flags, d.extra,
           {"version", "imageWidth", "imageHeight", "imagePath", "imageData", "shapes", "flags"});
    blob(d.image);
    for (size_t i = 0; i < d.shapes.size(); ++i) {
        auto &s = d.shapes[i];
        limit(s.points.size() > points);
        points -= s.points.size();
        validate(s, d.extent, i, l);
        blob(s.mask);
        fields(s.flags, s.extra,
               {"label", "points", "description", "group_id", "shape_type", "mask", "flags"});
    }
}
} // namespace detail
void verify(const Document &d, const Sources &sources) {
    bool embedded = std::holds_alternative<Bytes>(d.image);
    if (embedded != sources.embedded.has_value() || (!embedded && !sources.external)) {
        throw Invalid("unresolved image source");
    }
    if (sources.external) {
        if (d.path.empty() || relative_path(d.path) != relative_path(sources.external->path) ||
            sources.external->extent != d.extent) {
            throw Invalid("external image mismatch");
        }
    }
    if (embedded && *sources.embedded != d.extent) {
        throw Invalid("embedded dimensions");
    }
    if (embedded && sources.external && !sources.equivalent.value_or(false)) {
        throw Invalid("conflicting image sources");
    }
}
Export check(Document d, const Sources &sources, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &l) {
    if (key.target != profile().key) {
        throw std::invalid_argument("LabelMe profile mismatch");
    }
    detail::validate(d, l);
    verify(d, sources);
    auto validate = [&](const Extra &fields) {
        for (auto &f : fields) {
            detail::extension(f.second, l);
        }
    };
    validate(d.extra);
    for (auto &s : d.shapes) {
        validate(s.extra);
    }
    (void)detail::emit(d, {}, l, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = l.stop});
    return Export(std::move(d), std::move(plan), l);
}
uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw std::invalid_argument("Missing LabelMe sink");
    }
    plan_.require(current);
    return detail::emit(document_, sink, limits_, accepted);
}
} // namespace didpix::fmt::labelme
