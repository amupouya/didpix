#pragma once

/// @file
/// @brief Surface sampling with source identities, attributes and shading data.

#include <didpix/scene/attr.hpp>
#include <didpix/geo/mesh.hpp>

namespace didpix::scene {

/// Optional per-vertex shading normals and per-face texture coordinates
/// (one pair per corner, preserving seams). Texture IDs reference caller
/// assets. These spans and the attribute storage must outlive the surface.
struct Shading {
    std::span<const geo::Vec3> normals = {};
    std::span<const std::array<geo::Point2, 3>> uv = {};
    std::span<const Id> textures = {};
};

/// A surface observation linked to the original triangle and its three vertices.
struct SurfaceSample {
    Ref face;
    std::array<Ref, 3> vertices;
    geo::Point3 point;
    geo::Vec3 normal;
    std::optional<geo::Point2> uv;
    std::optional<Id> texture;
};

/// One source face contributing to an output primitive.
struct Link {
    std::size_t face;
    Id target;
};

/// Zero targets means lost. Shared targets may mix distinct segments.
/// The caller uses the source ref to inspect its face attributes.
struct Coverage {
    Ref face;
    std::size_t targets, shared;
};

class Surface {
public:
    Surface(geo::Mesh geometry, Attributes vertices, Attributes faces, Shading shading = {});

    [[nodiscard]] const geo::Mesh &geometry() const & noexcept { return geometry_; }

    const geo::Mesh &geometry() const && = delete;

    [[nodiscard]] const Attributes &vertices() const & noexcept { return vertices_; }

    const Attributes &vertices() const && = delete;

    [[nodiscard]] const Attributes &faces() const & noexcept { return faces_; }

    const Attributes &faces() const && = delete;

    [[nodiscard]] Shading shading() const noexcept { return shading_; }

    /// Weights follow the source triangle's winding.
    [[nodiscard]] SurfaceSample sample(std::size_t face, std::array<double, 3> weights) const;

    /// Audit a simplification mapping. Sort caller workspace in target/face
    /// order. Repeated links have no extra weight. One result per input face.
    void audit(std::span<Link> links, std::span<Coverage> out,
               const std::stop_token &stop = {}) const;

    /// Retain the full many-to-many correspondence, ordered by voxel then face.
    [[nodiscard]] std::vector<geo::FaceCell> voxelize(const geo::Grid3 &grid,
                                                      geo::VoxelBudget budget,
                                                      std::span<Coverage> out,
                                                      const std::stop_token &stop = {}) const;

private:
    geo::Mesh geometry_;
    Attributes vertices_, faces_;
    Shading shading_;
};

} // namespace didpix::scene
