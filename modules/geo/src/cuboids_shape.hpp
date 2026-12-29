#pragma once

#include <didpix/geo/cuboids.hpp>

namespace didpix::geo::cuboid_detail {

inline Vec3 half(const Cuboid &b) {
    require_finite(b.center);
    const auto s = b.size;
    if (!finite(Point3{s.x, s.y, s.z}) || s.x <= 0 || s.y <= 0 || s.z <= 0) {
        throw std::invalid_argument("Invalid cuboid size");
    }

    // A positive subnormal side can underflow when halved. Reject it before opposite faces
    // collapse.
    const auto h = s * .5;
    if (h.x == 0 || h.y == 0 || h.z == 0) {
        throw std::range_error("Cuboid half extent underflow");
    }
    return h;
}

inline Vec3 offset(Vec3 h, unsigned i) {
    return {i & 1 ? h.x : -h.x, i & 2 ? h.y : -h.y, i & 4 ? h.z : -h.z};
}

inline double positive(long double value) {
    auto d = static_cast<double>(value);
    if (!(d > 0) || !std::isfinite(d)) {
        throw std::range_error("Cuboid measurement out of range");
    }
    return d;
}

} // namespace didpix::geo::cuboid_detail
