#include <didpix/geo/grid.hpp>
#include <didpix/buf/access.hpp>
#include <limits>

namespace didpix::geo {

Grid3::Grid3(Cell shape, Point3 origin, Vec3 spacing, Rotation r)
    : shape_(shape), origin_(origin), spacing_(spacing), rotation_(r), back_(inverse(r)) {
    require_finite(origin);
    require_finite(Point3{spacing.x, spacing.y, spacing.z});
    if (!shape.x || !shape.y || !shape.z || spacing.x <= 0 || spacing.y <= 0 || spacing.z <= 0) {
        throw std::invalid_argument("Grid extents and spacing must be positive");
    }
    auto plane = std::uint64_t{shape.x} * shape.y;
    if (plane > std::numeric_limits<std::uint64_t>::max() / shape.z) {
        throw std::overflow_error("Grid size overflow");
    }
    count_ = plane * shape.z;
}

Point3 Grid3::local(Point3 p) const {
    const auto v = back_.apply(p - origin_);
    Point3 q{v.x / spacing_.x, v.y / spacing_.y, v.z / spacing_.z};
    if (!finite(q)) {
        throw std::range_error("Grid coordinates overflow");
    }
    return q;
}

Point3 Grid3::world(Point3 p) const {
    require_finite(p);
    auto q = origin_ + rotation_.apply({p.x * spacing_.x, p.y * spacing_.y, p.z * spacing_.z});
    if (!finite(q)) {
        throw std::range_error("World coordinates overflow");
    }
    return q;
}

Point3 Grid3::center(Cell c) const {
    (void)linear(c);
    return world({c.x + .5, c.y + .5, c.z + .5});
}

std::optional<Cell> Grid3::locate(Point3 p) const {
    auto q = local(p);
    if (q.x < 0 || q.y < 0 || q.z < 0 || q.x >= shape_.x || q.y >= shape_.y || q.z >= shape_.z) {
        return {};
    }
    // All coordinates are now nonnegative and representable, so truncation is floor.
    return Cell{static_cast<std::uint32_t>(q.x), static_cast<std::uint32_t>(q.y),
                static_cast<std::uint32_t>(q.z)};
}

void Grid3::locate(std::span<const Point3> input, std::span<std::optional<Cell>> output) const {
    buf::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        output[i] = locate(input[i]);
    }
}

std::uint64_t Grid3::linear(Cell c) const {
    if (c.x >= shape_.x || c.y >= shape_.y || c.z >= shape_.z) {
        throw std::out_of_range("Cell outside grid");
    }
    return (std::uint64_t{c.z} * shape_.y + c.y) * shape_.x + c.x;
}

Cell Grid3::cell(std::uint64_t i) const {
    if (i >= count_) {
        throw std::out_of_range("Index outside grid");
    }
    auto row = i / shape_.x;
    return {static_cast<std::uint32_t>(i % shape_.x), static_cast<std::uint32_t>(row % shape_.y),
            static_cast<std::uint32_t>(row / shape_.y)};
}

Section Grid3::section(Axis a, std::uint32_t index) const {
    auto x = rotation_.x_axis() * spacing_.x, y = rotation_.y_axis() * spacing_.y,
         z = rotation_.z_axis() * spacing_.z;
    switch (a) {
    case Axis::x:
        return {center({index, 0, 0}), y, z, shape_.y, shape_.z};
    case Axis::y:
        return {center({0, index, 0}), x, z, shape_.x, shape_.z};
    case Axis::z:
        return {center({0, 0, index}), x, y, shape_.x, shape_.y};
    }
    throw std::invalid_argument("Unknown section axis");
}

} // namespace didpix::geo
