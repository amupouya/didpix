#pragma once

#include <didpix/geo/coords.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/polys.hpp>
#include <array>
#include <vector>

namespace didpix::geo {

/// Center, positive full lengths in local XYZ order and local-to-world rotation.
/// All operands share physical units and a frame. Invalid geometry throws
/// invalid_argument. Requested results must be representable as doubles.
struct Cuboid {
    Point3 center;
    Vec3 size;
    Rotation rotation{};
};

using Vertices3 = std::array<Point3, 8>;

/// Each bit of the vertex index selects the positive side of X, Y, Z respectively.
[[nodiscard]] Vertices3 corners(const Cuboid &box);
[[nodiscard]] double volume(const Cuboid &box);
[[nodiscard]] double surface_area(const Cuboid &box);

/// Classify against local half-extents in computed coordinates.
[[nodiscard]] Location locate(const Cuboid &box, Point3 point);
[[nodiscard]] bool contains(const Cuboid &box, Point3 point);
[[nodiscard]] bool covers(const Cuboid &box, Point3 point);
[[nodiscard]] bool covers(const Cuboid &outer, const Cuboid &inner);

/// Disjoint spans of equal size. Discard output if any row fails.
void locate(const Cuboid &box, std::span<const Point3> input, std::span<Location> output);

/// Orthogonal XY projection of the entire solid, including tilted top corners.
[[nodiscard]] Polygon footprint(const Cuboid &box);

/// Keep points at or behind the plane in the direction of its outward normal.
struct Plane {
    Point3 point;
    Vec3 normal;
};

/// Outward-facing boundary loops in world coordinates. Point and edge contacts
/// and other zero-volume results have no faces.
struct Solid {
    std::vector<std::vector<Point3>> faces;
    double volume;
};

[[nodiscard]] Solid clip(const Cuboid &box, Plane plane);
[[nodiscard]] Solid intersection(const Cuboid &a, const Cuboid &b);

struct VolumeOverlap {
    double intersection_volume, union_volume, iou;
};

/// Scores use bounded local scratch without exporting the surface.
[[nodiscard]] VolumeOverlap overlap(const Cuboid &a, const Cuboid &b);
void overlap(std::span<const Cuboid> a, std::span<const Cuboid> b, std::span<VolumeOverlap> out);
void overlap(const Cuboid &reference, std::span<const Cuboid> boxes, std::span<VolumeOverlap> out);

} // namespace didpix::geo
