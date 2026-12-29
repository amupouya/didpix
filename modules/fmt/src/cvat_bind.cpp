#include "cvat.hpp"
#include <algorithm>
#include <numbers>

namespace didpix::fmt::cvat {

namespace {

bool outside(const Shape &shape) {
    return shape.outside.value_or(false) ||
           (shape.kind == Kind::skeleton && !shape.elements.empty() &&
            std::ranges::all_of(shape.elements, [](auto &e) { return e.outside.value_or(false); }));
}

ann::Geometry project(const Shape &shape, mask::Shape extent,
                      std::span<const ann::LandmarkId> labels, const Limits &limits) {
    const auto angle = shape.rotation.value_or(0);
    if (angle != 0 && shape.kind != Kind::box) {
        throw Invalid("unsupported rotated geometry");
    }
    switch (shape.kind) {
    case Kind::box: {
        auto box = std::get<geo::XYXY>(shape.geometry);
        if (angle == 0) {
            return box;
        }
        auto b = geo::convert<geo::CXCYWH>(box);
        return geo::OBB{b.cx, b.cy, b.w, b.h, angle * (std::numbers::pi / 180)};
    }
    case Kind::polygon: {
        geo::Polys p(1);
        p.front().shell = std::get<Points>(shape.geometry);
        if (geo::validate(p).issue != geo::PolyIssue::none) {
            throw Invalid("polygon topology");
        }
        return p;
    }
    case Kind::polyline:
        return std::get<Points>(shape.geometry);
    case Kind::skeleton:
    case Kind::points: {
        ann::Joints2 joints;
        std::set<ann::LandmarkId> ids;
        auto add = [&](const Shape &part) {
            if (part.rotation.value_or(0) != 0) {
                throw Invalid("rotated landmark");
            }
            for (auto point : std::get<Points>(part.geometry)) {
                if (joints.size() >= labels.size() || !ids.insert(labels[joints.size()]).second) {
                    throw Invalid("landmark mapping");
                }
                joints.push_back({labels[joints.size()], point});
            }
        };
        if (shape.kind == Kind::points) {
            add(shape);
        } else {
            for (auto &child : shape.elements) {
                add(child);
            }
        }
        if (joints.size() != labels.size()) {
            throw Invalid("landmark count");
        }
        return joints;
    }
    case Kind::mask: {
        auto &m = std::get<Mask>(shape.geometry);
        return ann::Region{
            rle::cvat(extent, m.crop, m.counts, {.counts = limits.counts, .stop = limits.stop})};
    }
    default:
        throw Invalid("no native geometry for tag or ellipse");
    }
}

} // namespace

Observation lookup(const Track &track, Id frame) {
    auto it = std::ranges::lower_bound(track.keys, frame, {}, &Shape::frame);
    if (it == track.keys.end() || it->frame != frame) {
        return {State::gap, {}};
    }
    return {outside(*it) ? State::barrier : State::observation, size_t(it - track.keys.begin())};
}

ann::Geometry geometry(const Shape &s, mask::Shape extent, std::span<const ann::LandmarkId> labels,
                       const Limits &limits) {
    detail::frame(extent);
    Report report{{Mode::image, {}}};
    detail::Validator validator(report, limits);
    validator.shape(s, extent, s.frame.has_value());
    return project(s, extent, labels, limits);
}

ann::Track bind(const Track &track, const Ids &identities, const Scope &scope,
                ann::ObjectKey object, mask::Shape extent, std::span<const Frame> frames,
                std::span<const ann::LandmarkId> labels, const Limits &limits) {
    detail::frame(extent);
    detail::poll(limits);
    if (scope.kind != Entity::track || !scope.sensor || frames.empty() ||
        frames.size() != track.keys.size()) {
        throw Invalid("frame bindings");
    }
    auto id = identities.find(scope, track.id);
    if (!id || (id->object && *id->object != object)) {
        throw Invalid("track identity");
    }
    Report report{{Mode::video, {}, {}, extent}};
    detail::Validator validator(report, limits);
    validator.track(track);
    std::vector<ann::Keyframe> keys;
    keys.reserve(frames.size());
    for (size_t i = 0; i < frames.size(); ++i) {
        detail::poll(limits);
        auto &f = frames[i];
        auto &s = track.keys[i];
        if (f.ordinal != s.frame || f.source.sensor != *scope.sensor ||
            f.source.scene != frames.front().source.scene ||
            f.space.kind != ann::SpaceKind::edges || (f.space.view && f.space.view != f.source) ||
            (i && f.at <= frames[i - 1].at)) {
            throw Invalid("frame source or clock");
        }
        // A position-based mapping cannot safely follow reordered sublabels.
        if (s.kind == Kind::skeleton && !std::ranges::equal(s.elements, track.keys.front().elements,
                                                            {}, &Shape::label, &Shape::label)) {
            throw Invalid("skeleton order");
        }
        auto space = f.space;
        space.view = f.source;
        auto attachment = std::make_shared<const ann::Attachment>(ann::Attachment{
            f.shape, object, f.revision, space, project(s, extent, labels, limits)});
        auto visibility = outside(s)                   ? ann::Visibility::outside
                          : s.occluded.value_or(false) ? ann::Visibility::occluded
                                                       : ann::Visibility::visible;
        keys.push_back(
            {f.at, f.tick, std::move(attachment), visibility, false, !s.keyframe.value_or(true)});
    }
    return ann::Track(id->local, object.id, std::move(keys));
}

} // namespace didpix::fmt::cvat
