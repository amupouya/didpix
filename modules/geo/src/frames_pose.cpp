#include <didpix/geo/frames.hpp>
#include <didpix/buf/access.hpp>

namespace didpix::geo {

namespace {

// Use one handedness for the rotation math. Apply the source and destination conventions at the
// frame boundaries.
Vec3 orient(Vec3 v, Hand hand) {
    if (hand == Hand::left) {
        v.z = -v.z;
    }
    return v;
}

Vec3 from_metric(Vec3 p, Frame f) {
    const double s = f.meters_per_unit;
    // Metric destinations already use the translation and rotation units.
    // Keep division for other scales to preserve rounding and overflow behavior.
    const auto out = orient(s == 1 ? p : Vec3{p.x / s, p.y / s, p.z / s}, f.hand);
    if (!finite(Point3{out.x, out.y, out.z})) {
        throw std::range_error("Pose result out of range");
    }
    return out;
}

} // namespace

Pose::Pose(Frame source, Frame target, Rotation rotation, Vec3 translation_m)
    : from_(source), to_(target), r_(rotation), t_(translation_m) {
    for (auto f : {source, target}) {
        if (!(f.meters_per_unit > 0 && std::isfinite(f.meters_per_unit)) ||
            (f.hand != Hand::left && f.hand != Hand::right)) {
            throw std::invalid_argument("Invalid frame convention");
        }
    }
    require_finite(Point3{t_.x, t_.y, t_.z});
}

Point3 Pose::apply(Point3 p) const {
    auto v = orient(p - Point3{}, from_.hand) * from_.meters_per_unit;
    return Point3{} + from_metric(r_.apply(v) + t_, to_);
}

Vec3 Pose::displacement(Vec3 v) const {
    return from_metric(r_.apply(orient(v, from_.hand) * from_.meters_per_unit), to_);
}

void Pose::apply(std::span<const Point3> input, std::span<Point3> output) const {
    buf::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        output[i] = apply(input[i]);
    }
}

Pose inverse(const Pose &p) {
    const auto r = inverse(p.rotation());
    return {p.target(), p.source(), r, r.apply(p.translation()) * (-1)};
}

Pose then(const Pose &a, const Pose &b) {
    if (a.target() != b.source()) {
        throw std::invalid_argument("Frame chain mismatch");
    }
    return {a.source(), b.target(), then(a.rotation(), b.rotation()),
            b.rotation().apply(a.translation()) + b.translation()};
}

Pose interpolate(const Pose &a, const Pose &b, double t0, double t1, double t) {
    if (a.source() != b.source() || a.target() != b.target() || !std::isfinite(t0) ||
        !std::isfinite(t1) || !(t0 < t1 && t >= t0 && t <= t1)) {
        throw std::invalid_argument("Incompatible poses or invalid time");
    }
    const auto f =
        std::isfinite(t1 - t0) ? (t - t0) / (t1 - t0) : (t / 2 - t0 / 2) / (t1 / 2 - t0 / 2);
    const auto u = a.translation(), v = b.translation();
    return {a.source(),
            a.target(),
            slerp(a.rotation(), b.rotation(), f),
            {std::lerp(u.x, v.x, f), std::lerp(u.y, v.y, f), std::lerp(u.z, v.z, f)}};
}

} // namespace didpix::geo
