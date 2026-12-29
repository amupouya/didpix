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
    Profile result{{"labelme", std::string(version), "json", "image", "shapes"},
                   "pixels",
                   "ordered continuous points and inclusive mask corners"};
    for (auto &operation : result.operations) {
        operation = {
            Status::partial,
            "Analytic circles retained as wire parameters. Image codecs supplied by caller.",
            "LabelMe v5.8.1 label_file.py and utils/shape.py",
            {"label", "shape_type", "points", "mask", "group_id", "flags", "description"},
            {"image"}};
    }
    return result;
}

namespace detail {
Bytes binary(std::string_view s, size_t &remaining, const Limits &limits) {
    poll(limits);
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
        poll(limits);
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

std::string base64(const Bytes &data, const Limits &limits) {
    limit(data.size() > limits.binary || data.size() > (SIZE_MAX / 4) * 3);
    std::string out(simdutf::base64_length_from_binary(data.size()), '\0');
    size_t i = 0, at = 0;
    while (i < data.size()) {
        poll(limits);
        size_t n = std::min(data.size() - i, size_t(3 * 16384));
        at += simdutf::binary_to_base64(reinterpret_cast<const char *>(data.data() + i), n,
                                        out.data() + at);
        i += n;
    }
    return out;
}

namespace {

bool valid_point_count(Kind kind, size_t count) {
    switch (kind) {
    case Kind::polygon:
        return count >= 3;
    case Kind::linestrip:
        return count >= 2;
    case Kind::point:
        return count == 1;
    case Kind::line:
    case Kind::rectangle:
    case Kind::circle:
    case Kind::mask:
        return count == 2;
    }
    return false;
}

} // namespace

void validate(const Shape &shape, mask::Shape extent, std::optional<size_t> index,
              const Limits &limits) {
    poll(limits);
    limit(shape.label.size() > limits.text || shape.points.size() > limits.points);
    if (shape.label.empty() || shape.kind < Kind::rectangle || shape.kind > Kind::mask) {
        throw Invalid("label or shape_type", index);
    }
    const auto n = shape.points.size();
    if (!valid_point_count(shape.kind, n)) {
        throw Invalid("points", index);
    }
    for (size_t i = 0; i < n; ++i) {
        if (!(i % 2048)) {
            poll(limits);
        }
        if (!std::isfinite(shape.points[i].x) || !std::isfinite(shape.points[i].y)) {
            throw Invalid("coordinates", index);
        }
    }
    if (auto p = std::get_if<std::string>(&shape.description)) {
        limit(p->size() > limits.text);
    }
    if (auto p = std::get_if<std::string>(&shape.group)) {
        limit(p->size() > limits.text);
    }
    if (shape.kind == Kind::mask) {
        auto p = std::get_if<Bytes>(&shape.mask);
        if (!p || p->empty()) {
            throw Invalid("mask", index);
        }
        (void)crop(shape, extent);
    } else if (std::holds_alternative<Bytes>(shape.mask)) {
        throw Invalid("unexpected mask", index);
    }
}

void validate(const Document &document, const Limits &limits) {
    poll(limits);
    limit(document.path.size() > limits.text || document.shapes.size() > limits.shapes);
    if (document.extent.depth != 1 || !document.extent.width || !document.extent.height) {
        throw Invalid("image dimensions");
    }
    if (!document.path.empty()) {
        (void)relative_path(document.path);
    } else if (!std::holds_alternative<Bytes>(document.image)) {
        throw Invalid("imagePath");
    }
    size_t remaining_points = limits.points;
    size_t remaining_bytes = limits.binary;
    size_t remaining_extra = limits.extensions;

    auto check_blob = [&](const Field<Bytes> &field) {
        if (auto p = std::get_if<Bytes>(&field)) {
            if (p->empty()) {
                throw Invalid("empty embedded resource");
            }
            limit(p->size() > remaining_bytes);
            remaining_bytes -= p->size();
        }
    };
    auto check_fields = [&](const Flags &flags, const Extra &other,
                            std::initializer_list<std::string_view> reserved) {
        std::set<std::string_view> names;
        for (auto &f : flags) {
            limit(f.first.size() > limits.text);
            if (f.first.empty() || !names.insert(f.first).second) {
                throw Invalid("flags");
            }
        }
        names.clear();
        for (auto &[key, raw] : other) {
            limit(key.size() > remaining_extra);
            remaining_extra -= key.size();
            limit(raw.size() > remaining_extra);
            remaining_extra -= raw.size();
            if (!names.insert(key).second || std::ranges::find(reserved, key) != reserved.end()) {
                throw Invalid("extension key");
            }
        }
    };
    check_fields(
        document.flags, document.extra,
        {"version", "imageWidth", "imageHeight", "imagePath", "imageData", "shapes", "flags"});
    check_blob(document.image);
    for (size_t i = 0; i < document.shapes.size(); ++i) {
        auto &shape = document.shapes[i];
        limit(shape.points.size() > remaining_points);
        remaining_points -= shape.points.size();
        validate(shape, document.extent, i, limits);
        check_blob(shape.mask);
        check_fields(shape.flags, shape.extra,
                     {"label", "points", "description", "group_id", "shape_type", "mask", "flags"});
    }
}

} // namespace detail

void verify(const Document &document, const Sources &sources) {
    bool embedded = std::holds_alternative<Bytes>(document.image);
    if (embedded != sources.embedded.has_value() || (!embedded && !sources.external)) {
        throw Invalid("unresolved image source");
    }
    if (sources.external) {
        if (document.path.empty() ||
            relative_path(document.path) != relative_path(sources.external->path) ||
            sources.external->extent != document.extent) {
            throw Invalid("external image mismatch");
        }
    }
    if (embedded && *sources.embedded != document.extent) {
        throw Invalid("embedded dimensions");
    }
    if (embedded && sources.external && !sources.equivalent.value_or(false)) {
        throw Invalid("conflicting image sources");
    }
}

Export check(Document document, const Sources &sources, ExportKey key,
             std::span<const Finding> findings, std::span<const Finding> decisions,
             const Limits &limits) {
    if (key.target != profile().key) {
        throw std::invalid_argument("LabelMe profile mismatch");
    }
    detail::validate(document, limits);
    verify(document, sources);
    auto validate = [&](const Extra &fields) {
        for (auto &f : fields) {
            detail::extension(f.second, limits);
        }
    };
    validate(document.extra);
    for (auto &s : document.shapes) {
        validate(s.extra);
    }
    (void)detail::emit(document, {}, limits, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(document), std::move(plan), limits);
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
