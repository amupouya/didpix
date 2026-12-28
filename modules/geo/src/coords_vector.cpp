#include <didpix/geo/coords.hpp>
#include <algorithm>

namespace didpix::geo {

double norm(Vec2 v) {
    return distance(Point2{}, Point2{v.x, v.y});
}

double norm(Vec3 v) {
    return distance(Point3{}, Point3{v.x, v.y, v.z});
}

// Divide components before taking a norm. This also handles subnormals for
// which forming a reciprocal of the original magnitude would overflow.
Vec2 unit(Vec2 v) {
    require_finite(Point2{v.x, v.y});
    const auto scale = std::max(std::abs(v.x), std::abs(v.y));
    if (scale == 0) {
        throw std::invalid_argument("Zero direction");
    }
    const Vec2 scaled{v.x / scale, v.y / scale};
    return scaled * (1 / std::hypot(scaled.x, scaled.y));
}

Vec3 unit(Vec3 v) {
    require_finite(Point3{v.x, v.y, v.z});
    const auto scale = std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)});
    if (scale == 0) {
        throw std::invalid_argument("Zero direction");
    }
    const Vec3 scaled{v.x / scale, v.y / scale, v.z / scale};
    return scaled * (1 / std::hypot(scaled.x, scaled.y, scaled.z));
}

} // namespace didpix::geo
