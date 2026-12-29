#include "cvat.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::cvat {

Invalid::Invalid(std::string key, uint64_t row, uint64_t index)
    : std::invalid_argument("Invalid CVAT " + key + " near line " + std::to_string(row)),
      field(std::move(key)), line(row), record(index) {}

Profile profile(Mode mode) {
    if (mode != Mode::image && mode != Mode::video) {
        throw std::invalid_argument("Unsupported CVAT mode");
    }
    Profile result{{"cvat", "1.1", "xml", mode == Mode::image ? "image" : "video",
                    mode == Mode::image ? "annotation" : "interpolation"},
                   "pixels",
                   "continuous edges, clockwise degrees"};
    for (auto &operation : result.operations) {
        operation = {
            Status::partial,
            "Explicit frame bindings. Ellipse and tag records have no direct ann geometry.",
            "CVAT native XML 1.1, tests/cvat.cpp",
            {"label", "group_id", "attributes", "source", "occluded", "outside", "rotation",
             "keyframe", "z_order"},
            {"meta"}};
    }
    return result;
}

namespace detail {
namespace {

void require(bool valid, View key) {
    if (!valid) {
        throw Invalid(std::string(key));
    }
}

} // namespace

Validator::Validator(Report &out, const Limits &bounds) : report(out), limits(bounds) {
    poll(limits);
    for (auto &r : out.header.rules) {
        if (!r.mutable_value) {
            fixed.emplace(r.label, r.name);
        }
    }
}

void Validator::fields(const Fields &values, std::initializer_list<View> reserved) {
    limit(values.size() > limits.attributes - attributes);
    attributes += values.size();
    std::set<View> seen;
    for (auto &[key, v] : values) {
        limit(key.size() > limits.text || v.size() > limits.text);
        require(!key.empty() && seen.insert(key).second &&
                    std::ranges::find(reserved, key) == reserved.end(),
                "duplicate or reserved field");
    }
}

void Validator::shape(const Shape &s, mask::Shape extent, bool track, bool element) {
    poll(limits);
    limit(report.shapes >= limits.shapes || s.label.size() > limits.text);
    ++report.shapes;
    require(s.kind >= Kind::box && s.kind <= Kind::ellipse, "shape type");
    require(!s.label.empty() || (track && !element), "label");
    if (!element) {
        require(track == s.frame.has_value(), "frame");
    } else {
        require(s.kind == Kind::points, "skeleton element");
    }
    require(!s.rotation || std::isfinite(*s.rotation), "rotation");
    require(s.kind == Kind::skeleton || s.elements.empty(), "nested shapes");
    fields(s.attributes);
    fields(s.extra,
           {"label",   "source", "group_id", "frame", "outside", "occluded", "keyframe", "rotation",
            "z_order", "xtl",    "ytl",      "xbr",   "ybr",     "points",   "rle",      "left",
            "top",     "width",  "height",   "cx",    "cy",      "rx",       "ry"});
    switch (s.kind) {
    case Kind::tag:
        require(!track && s.geometry.index() == 0, "tag");
        break;
    case Kind::skeleton: {
        require(!s.elements.empty() && s.geometry.index() == 0, "skeleton");
        std::set<View> labels;
        for (auto &e : s.elements) {
            require(labels.insert(e.label).second && (!e.frame || e.frame == s.frame),
                    "skeleton label or frame");
            shape(e, extent, track, true);
        }
        break;
    }
    case Kind::box: {
        auto b = std::get_if<geo::XYXY>(&s.geometry);
        require(b && geo::validate(*b).issue == geo::BoxIssue::none, "box");
        break;
    }
    case Kind::polygon:
    case Kind::polyline:
    case Kind::points: {
        auto p = std::get_if<Points>(&s.geometry);
        size_t minimum = s.kind == Kind::polygon ? 3 : s.kind == Kind::polyline ? 2 : 1;
        require(p && p->size() >= minimum, "points");
        limit(p->size() > limits.points - report.points);
        report.points += p->size();
        for (size_t i = 0; i < p->size(); ++i) {
            if (!(i % 2048)) {
                poll(limits);
            }
            require(geo::finite((*p)[i]), "point");
        }
        break;
    }
    case Kind::mask: {
        auto m = std::get_if<Mask>(&s.geometry);
        require(m != nullptr, "mask");
        frame(extent);
        limit(m->counts.size() > limits.counts - report.counts);
        report.counts += m->counts.size();
        auto crop = mask::extent(extent, m->crop);
        require(crop.depth == 1 && crop.width && crop.height, "mask crop");
        (void)rle::inspect(m->counts, crop, {.counts = limits.counts, .stop = limits.stop});
        break;
    }
    case Kind::ellipse: {
        auto e = std::get_if<Ellipse>(&s.geometry);
        require(e && geo::finite(e->center) && geo::finite(e->right_top), "ellipse");
        break;
    }
    }
}

void Validator::record(const Record &item) {
    poll(limits);
    limit(report.records >= limits.records);
    bool video = report.header.mode == Mode::video;
    require(video == std::holds_alternative<Track>(item), "mode");
    auto id = std::visit([](auto &r) { return r.id; }, item);
    require(ids.insert(id).second, "duplicate record id");
    if (auto img = std::get_if<Image>(&item)) {
        frame(img->extent);
        (void)relative_path(img->name);
        fields(img->extra, {"id", "name", "width", "height"});
        for (auto &s : img->shapes) {
            shape(s, img->extent, false);
        }
    } else {
        track(std::get<Track>(item));
    }
    ++report.records;
}

void Validator::track(const Track &t) {
    require(!t.keys.empty() && !t.label.empty(), "empty track");
    fields(t.extra, {"id", "label", "source", "group_id"});
    fields(t.attributes);
    std::map<std::pair<View, View>, View> constants;
    auto inspect = [&](View label, const Fields &values) {
        for (auto &[name, value] : values) {
            auto key = std::pair<View, View>{label, name};
            if (!fixed.contains(key)) {
                continue;
            }
            auto [it, ok] = constants.emplace(key, value);
            require(ok || it->second == value, "immutable track attribute");
        }
    };
    inspect(t.label, t.attributes);
    std::optional<Id> previous;
    for (auto &s : t.keys) {
        shape(s, report.header.original.value_or(mask::Shape{}), true);
        require(!previous || *s.frame > *previous, "track order");
        require(s.kind == t.keys.front().kind, "mixed track kinds");
        require(s.label.empty() || s.label == t.label, "track label");
        previous = s.frame;
        inspect(t.label, s.attributes);
        for (auto &e : s.elements) {
            inspect(e.label, e.attributes);
        }
    }
}

} // namespace detail

Export check(Document document, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &limits) {
    if (key.target != profile(document.header.mode).key) {
        throw std::invalid_argument("CVAT export profile mismatch");
    }

    // Reparse the retained XML before export. Editing the typed header alone would otherwise
    // leave contradictory metadata in the emitted file.
    auto parsed = header(document.header.metadata, document.header.mode, limits);
    if (parsed.mode != document.header.mode || parsed.original != document.header.original ||
        parsed.task != document.header.task || parsed.rules != document.header.rules) {
        throw Invalid("metadata mismatch");
    }
    document.header = std::move(parsed);
    Report r{document.header};
    detail::Validator validator(r, limits);
    for (auto &item : document.records) {
        validator.record(item);
    }
    (void)detail::emit(document, limits, {}, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(document), std::move(plan), limits);
}

uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw std::invalid_argument("Missing CVAT XML destination");
    }
    plan_.require(current);
    return detail::emit(data_, limits_, sink, accepted);
}

} // namespace didpix::fmt::cvat
