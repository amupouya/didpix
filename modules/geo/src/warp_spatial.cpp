#include <didpix/geo/warp.hpp>
#include <didpix/buf/access.hpp>

namespace didpix::geo {

Cuboid warp(const Pose &pose, const Cuboid &box) {
    // Directions omit translation. Normalize away the frame scale here and apply it once to the
    // three side lengths below.
    const auto x = unit(pose.displacement(box.rotation.x_axis()));
    const auto y = unit(pose.displacement(box.rotation.y_axis()));
    const auto s = box.size;
    if (!finite(Point3{s.x, s.y, s.z}) || s.x <= 0 || s.y <= 0 || s.z <= 0) {
        throw std::invalid_argument("Invalid cuboid size");
    }
    const auto size = s * (pose.source().meters_per_unit / pose.target().meters_per_unit);
    if (!finite(Point3{size.x, size.y, size.z}) || size.x <= 0 || size.y <= 0 || size.z <= 0) {
        throw std::range_error("Mapped extents out of range");
    }
    return {pose.apply(box.center), size, basis(x, y, cross(x, y))};
}

void warp(const Pose &pose, std::span<const Cuboid> boxes, std::span<Cuboid> out) {
    buf::check_batch(boxes, out);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        out[i] = warp(pose, boxes[i]);
    }
}

Segment3 warp(const Pose &pose, Segment3 s) {
    return {pose.apply(s.a), pose.apply(s.b)};
}

} // namespace didpix::geo
