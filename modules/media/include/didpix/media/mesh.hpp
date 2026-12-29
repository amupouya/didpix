#pragma once

/// @file
/// @brief Static triangle assets with per-vertex shading and explicit sidecars.

#include <didpix/media/probe.hpp>
#include <didpix/scene/mesh.hpp>
#include <string>
#include <memory>

namespace didpix::media {

/// One material group in world coordinates. UV seams may split vertices.
/// diffuse references a caller-supplied resource, never an implicit file read.
struct MeshPart {
    std::string name, material, diffuse;
    std::vector<geo::Point3> vertices;
    std::vector<geo::Face> faces;
    std::vector<geo::Vec3> normals;
    std::vector<geo::Point2> uv;
    std::vector<std::array<float, 4>> colors;

    /// Embedded glTF base color, shared across material groups. The encoded
    /// PNG or JPEG is retained for lazy decoding. External paths use diffuse.
    std::shared_ptr<const Bytes> embedded = {};
};

struct Resource {
    std::string name;
    Bytes bytes;
};

struct MeshFile {
    Bytes primary;
    std::vector<Resource> resources;
};

/// Import static OBJ, PLY or glTF primitives. Bake node transforms but never
/// triangulate polygons or load missing sidecars from the filesystem.
[[nodiscard]] std::vector<MeshPart> read_mesh(io::Reader input, Format format,
                                              std::span<const Resource> resources = {},
                                              const Limits &limits = {});

/// Export a triangle asset. OBJ and JSON glTF may return companion files.
/// PLY accepts a single part without texture references. Materials describe
/// the base color texture only. Embedded images require a glTF destination.
[[nodiscard]] MeshFile encode_mesh(std::span<const MeshPart> parts, Format format,
                                   const Limits &limits = {});

} // namespace didpix::media
