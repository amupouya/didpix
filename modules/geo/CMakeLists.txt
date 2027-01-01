# A domain permission. Consumers link only the individual families they use.
didpix_declare(geo buf)

# 2D and 3D point, vector and coordinate conventions, finite checks, presence, distance,
# extrema, nearest and permutation.
didpix_declare(geo.coords buf)
didpix_library(geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/coords.hpp
    SOURCES
        src/coords_rows.hpp
        src/coords_distance.cpp
        src/coords_extrema.cpp
        src/coords_nearest.cpp
        src/coords_permute.cpp
        src/coords_validate.cpp
        src/coords_vector.cpp
    TESTS
        tests/coords_distance.cpp
        tests/coords_extrema.cpp
        tests/coords_nearest.cpp
        tests/coords_permute.cpp
        tests/coords_validate.cpp
        tests/coords_vector.cpp
)

# Robust orientation, collinearity, coplanarity and classification signs, including
# degeneracies. Numerical fallback stays private.
didpix_declare(geo.pred buf geo.coords)
didpix_library(geo.pred
    BACKEND cmake/pred.cmake
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/pred.hpp
    SOURCES
        src/pred_batch.cpp
        src/pred_determinant.hpp
        src/pred_sign.cpp
    TESTS
        tests/pred.cpp
)

# Axis-aligned representations, conversion, scaling, validation, measurement, clipping,
# containment, bounds, overlap and bounded pair queries. No polygon engine.
didpix_declare(geo.boxes buf geo.coords)
didpix_library(geo.boxes
    PRIVATE buf
    HEADERS
        include/didpix/geo/boxes.hpp
        include/didpix/geo/box_join.hpp
    SOURCES
        src/boxes_clip.cpp
        src/boxes_convert.cpp
        src/boxes_ops.hpp
        src/boxes_measure.cpp
        src/boxes_overlap.cpp
        src/boxes_pairs.cpp
        src/boxes_relations.cpp
        src/boxes_scale.cpp
        src/boxes_validate.cpp
    TESTS
        tests/boxes_clip.cpp
        tests/boxes_convert.cpp
        tests/boxes_measure.cpp
        tests/boxes_overlap.cpp
        tests/boxes_pairs.cpp
        tests/boxes_relations.cpp
        tests/boxes_scale.cpp
        tests/boxes_validate.cpp
        tests/boxes_windows.cpp
)

# Affine and projective maps, crop, resize, flip, rotation, padding, inversion and point
# mapping. No resampling.
didpix_declare(geo.maps buf geo.coords)
didpix_library(geo.maps
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/maps.hpp
    SOURCES
        src/maps_image.cpp
        src/maps_matrix.cpp
    TESTS
        tests/maps.cpp
)

# Units, axes, handedness, rigid poses, composition, inverse and interpolation at a given time.
# No sensor selection.
didpix_declare(geo.frames buf geo.coords)
didpix_library(geo.frames
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/frames.hpp
    SOURCES
        src/frames_pose.cpp
        src/frames_rotation.cpp
    TESTS
        tests/frames.cpp
)

# Lines, segments and paths, projection, intersection, distance, lengths, nearest, clipping and
# simplification.
didpix_declare(geo.paths buf geo.coords geo.pred geo.boxes)
didpix_library(geo.paths
    PUBLIC geo.coords
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/paths.hpp
    SOURCES
        src/paths_clip.cpp
        src/paths_metric.hpp
        src/paths_ops.hpp
        src/paths_runs.hpp
        src/paths_distance.cpp
        src/paths_intersect.cpp
        src/paths_length.cpp
        src/paths_membership.cpp
        src/paths_nearest.cpp
        src/paths_project.cpp
        src/paths_simplify.cpp
    TESTS
        tests/paths_clip.cpp
        tests/paths_distance.cpp
        tests/paths_intersect.cpp
        tests/paths_length.cpp
        tests/paths_membership.cpp
        tests/paths_nearest.cpp
        tests/paths_project.cpp
        tests/paths_simplify.cpp
)

# Intrinsics, distortion, rectification, projection, rays, triangulation, metric depth,
# disparity and residuals.
didpix_declare(geo.camera buf geo.coords geo.frames geo.maps)
didpix_library(geo.camera
    PUBLIC geo.coords geo.maps geo.frames
    PRIVATE buf
    HEADERS
        include/didpix/geo/camera.hpp
    SOURCES
        src/camera_lens.cpp
        src/camera_project.cpp
        src/camera_stereo.cpp
    TESTS
        tests/camera_lens.cpp
        tests/camera_stereo.cpp
)

# Lattice origin, axes, spacing, indexing, voxel membership and sections. No voxel payloads.
didpix_declare(geo.grid buf geo.coords geo.frames)
didpix_library(geo.grid
    PUBLIC geo.coords geo.frames
    PRIVATE buf
    HEADERS
        include/didpix/geo/grid.hpp
    SOURCES
        src/grid.cpp
    TESTS
        tests/grid.cpp
)

# Rings, holes, topology, winding, moments, containment, Boolean operations, clipping and
# overlap.
didpix_declare(geo.polys buf geo.coords geo.pred geo.boxes geo.paths)
didpix_library(geo.polys
    BACKEND cmake/polys.cmake
    PUBLIC geo.coords geo.boxes
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/polys.hpp
    SOURCES
        src/polys_boolean.cpp
        src/polys_contains.cpp
        src/polys_backend.hpp
        src/polys_ops.hpp
        src/polys_measure.cpp
        src/polys_minimum.cpp
        src/polys_overlap.cpp
        src/polys_ring.cpp
        src/polys_validate.cpp
    TESTS
        tests/polys_boolean.cpp
        tests/polys_contains.cpp
        tests/polys_measure.cpp
        tests/polys_minimum.cpp
        tests/polys_overlap.cpp
        tests/polys_ring.cpp
        tests/polys_validate.cpp
)

# Faces, normals, area, ray hits, nearest surface and face-to-voxel correspondence.
didpix_declare(geo.mesh buf geo.coords geo.pred geo.frames geo.grid)
didpix_library(geo.mesh
    PUBLIC geo.coords geo.grid
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/mesh.hpp
    SOURCES
        src/mesh_query.cpp
        src/mesh_surface.cpp
        src/mesh_voxels.cpp
    TESTS
        tests/mesh_query.cpp
        tests/mesh_surface.cpp
        tests/mesh_voxels.cpp
)

# Oriented rectangles, canonical forms, corners, exact conversion, explicit fitting, clipping
# and overlap.
didpix_declare(geo.obb buf geo.coords geo.pred geo.boxes geo.polys)
didpix_library(geo.obb
    PUBLIC geo.coords geo.boxes geo.polys
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/obb.hpp
    SOURCES
        src/obb_corners.cpp
        src/obb_ops.hpp
        src/obb_fit.cpp
        src/obb_overlap.cpp
        src/obb_relations.cpp
        src/obb_validate.cpp
    TESTS
        tests/obb_corners.cpp
        tests/obb_fit.cpp
        tests/obb_overlap.cpp
        tests/obb_relations.cpp
        tests/obb_validate.cpp
)

# Full 3D orientation, volume, containment, plane clipping, footprint, intersection and
# overlap. A yaw-only shortcut never stands in for general rotation.
didpix_declare(geo.cuboids buf geo.coords geo.pred geo.frames geo.polys)
didpix_library(geo.cuboids
    PUBLIC geo.coords geo.frames geo.polys
    PRIVATE geo.pred buf
    HEADERS
        include/didpix/geo/cuboids.hpp
    SOURCES
        src/cuboids_shape.hpp
        src/cuboids_shape.cpp
        src/cuboids_solid.cpp
    TESTS
        tests/cuboids_shape.cpp
        tests/cuboids_solid.cpp
)

# Map complete shapes, preserve input indices and report exact versus enclosing results. Pixel
# and mask resampling remain outside geo.
didpix_declare(geo.warp buf geo.coords geo.boxes geo.paths geo.polys geo.obb geo.maps geo.frames geo.cuboids)
didpix_library(geo.warp
    PUBLIC geo.coords geo.maps geo.boxes geo.obb geo.paths geo.polys geo.frames geo.cuboids
    PRIVATE buf
    HEADERS
        include/didpix/geo/warp.hpp
    SOURCES
        src/warp_map.hpp
        src/warp_path.cpp
        src/warp_region.cpp
        src/warp_spatial.cpp
    TESTS
        tests/warp_path.cpp
        tests/warp_region.cpp
        tests/warp_spatial.cpp
)
