#include <didpix/ann/track.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/obb.hpp>
#include <cmath>
#include <numbers>

namespace didpix::ann {

namespace {

template <class Joints>
TrackSample blend(const Joints &a, const Joints &b, double t) {
    // Interpolation pairs joints by position in the sequence. Both length and landmark identity
    // must agree.
    if (a.size() != b.size()) {
        return {SampleKind::incompatible};
    }
    Joints out = a;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (a[i].id != b[i].id) {
            return {SampleKind::incompatible};
        }
        auto &p = out[i].point;
        const auto &q = b[i].point;
        p.x = std::lerp(p.x, q.x, t);
        p.y = std::lerp(p.y, q.y, t);
        if constexpr (requires { p.z; }) {
            p.z = std::lerp(p.z, q.z, t);
        }
    }
    return {SampleKind::interpolated, std::make_shared<const Geometry>(std::move(out))};
}

} // namespace

TrackSample interpolate(const Keyframe &keyframe, const Keyframe &b, Instant at,
                        std::uint64_t max_gap_ns) {
    if (keyframe.at.segment != at.segment || b.at.segment != at.segment ||
        !(keyframe.at < at && at < b.at) || scene::gap(keyframe.at.time, b.at.time) > max_gap_ns) {
        return {SampleKind::gap};
    }
    for (auto k : {&keyframe, &b}) {
        if (k->visibility == Visibility::outside || k->visibility == Visibility::lost) {
            return {SampleKind::barrier};
        }
    }
    if (!keyframe.shape || !b.shape || keyframe.shape->object.id != b.shape->object.id) {
        return {SampleKind::incompatible};
    }
    const auto &u = keyframe.shape->space, &v = b.shape->space;
    if (u.kind != v.kind || u.frame != v.frame || u.calibration != v.calibration ||
        u.view.has_value() != v.view.has_value() ||
        (u.view && (u.view->sensor != v.view->sensor || u.view->scene != v.view->scene))) {
        return {SampleKind::incompatible};
    }
    const auto &x = keyframe.shape->geometry, &y = b.shape->geometry;
    if (x.index() != y.index()) {
        return {SampleKind::incompatible};
    }
    const double t = double(scene::gap(at.time, keyframe.at.time)) /
                     double(scene::gap(b.at.time, keyframe.at.time));
    auto l = [&](double p, double q) { return std::lerp(p, q, t); };
    auto result = [](auto value) {
        return TrackSample{SampleKind::interpolated, std::make_shared<const Geometry>(value)};
    };
    if (auto p = std::get_if<geo::XYXY>(&x)) {
        auto q = std::get<geo::XYXY>(y);
        return result(geo::XYXY{l(p->x1, q.x1), l(p->y1, q.y1), l(p->x2, q.x2), l(p->y2, q.y2)});
    }
    if (auto p = std::get_if<geo::OBB>(&x)) {
        auto q = std::get<geo::OBB>(y);
        constexpr auto turn = 2 * std::numbers::pi;
        double angle = std::remainder(p->angle, turn);
        return result(
            geo::OBB{l(p->cx, q.cx), l(p->cy, q.cy), l(p->w, q.w), l(p->h, q.h),
                     angle + t * std::remainder(std::remainder(q.angle, turn) - angle, turn)});
    }
    if (auto p = std::get_if<geo::Cuboid>(&x)) {
        auto q = std::get<geo::Cuboid>(y);
        return result(geo::Cuboid{
            {l(p->center.x, q.center.x), l(p->center.y, q.center.y), l(p->center.z, q.center.z)},
            {l(p->size.x, q.size.x), l(p->size.y, q.size.y), l(p->size.z, q.size.z)},
            geo::slerp(p->rotation, q.rotation, t)});
    }
    if (auto p = std::get_if<Joints2>(&x)) {
        return blend(*p, std::get<Joints2>(y), t);
    }
    if (auto p = std::get_if<Joints3>(&x)) {
        return blend(*p, std::get<Joints3>(y), t);
    }
    return {SampleKind::unsupported};
}

} // namespace didpix::ann
