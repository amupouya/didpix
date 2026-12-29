#pragma once

/// @file
/// @brief Indexed triangle surfaces, spatial queries and grid intersections.

#include <didpix/geo/coords.hpp>
#include <didpix/geo/grid.hpp>
#include <array>
#include <stop_token>
#include <vector>

namespace didpix::geo {

/// Indices in original vertex order. Winding determines the face normal.
using Face = std::array<std::size_t, 3>;

/// Face orientation follows vertex winding. Area uses squared world units.
struct FaceMetrics {
    Vec3 normal;
    double area;
};

/// A half-line extending from the origin in the specified direction.
struct Ray {
    Point3 origin;
    Vec3 direction;
};

/// Distance is in world units. Weights follow the original face indices.
struct SurfaceHit {
    std::size_t face;
    Point3 point;
    double distance;
    std::array<double, 3> weights;
};

struct FaceCell {
    std::size_t face;
    Cell cell;
    bool operator==(const FaceCell &) const = default;
};

/// Hard limits on visited grid blocks and emitted face/cell pairs.
struct VoxelBudget {
    std::size_t blocks, pairs;
};

/// Immutable indexed triangle surface, including open and disconnected sheets.
/// Takes ownership and prepares a balanced bounding volume hierarchy once.
/// Rejects nonfinite vertices, invalid indices and zero-area triangles.
/// Areas and intermediate vector products must fit in double precision.
class Mesh {
public:
    /// Take ownership of the vertex and index arrays and build the spatial index.
    Mesh(std::vector<Point3> vertices, std::vector<Face> faces);

    [[nodiscard]] std::span<const Point3> vertices() const noexcept { return vertices_; }

    [[nodiscard]] std::span<const Face> faces() const noexcept { return faces_; }

    /// Measure the face at its original index.
    [[nodiscard]] FaceMetrics measure(std::size_t face) const;

    /// Sum triangle areas, including disconnected parts of the surface.
    [[nodiscard]] double area() const noexcept { return area_; }

    /// Two-sided first hit at nonnegative distance. Parallel rays miss.
    /// Ties in either query resolve to the smallest original face index.
    [[nodiscard]] std::optional<SurfaceHit> hit(Ray ray) const;

    /// Find the closest surface point, retaining the contributing triangle.
    [[nodiscard]] std::optional<SurfaceHit> nearest(Point3 point) const;

    /// Aligned disjoint spans. Discard output if any query fails.
    void hit(std::span<const Ray> rays, std::span<std::optional<SurfaceHit>> output) const;

    /// Write one nearest-surface result per query in input order.
    void nearest(std::span<const Point3> points, std::span<std::optional<SurfaceHit>> output) const;

    /// Conservative surface occupancy in continuous grid coordinates. Closed
    /// cells on both sides of a contact are included. Preserve all face IDs.
    /// Throws length_error on excess and runtime_error on cancellation.
    [[nodiscard]] std::vector<FaceCell> voxels(const Grid3 &grid, VoxelBudget budget,
                                               std::stop_token stop = {}) const;

private:
    struct Node {
        Point3 lo, hi;
        std::size_t begin, end, left = 0, right = 0;
    };

    std::vector<Point3> vertices_;
    std::vector<Face> faces_;
    std::vector<std::size_t> order_;
    std::vector<Node> nodes_;
    double area_ = 0;
    std::size_t build(std::size_t begin, std::size_t end);
    template <bool cast>
    std::optional<SurfaceHit> query(Point3 origin, Vec3 direction) const;
};

} // namespace didpix::geo
