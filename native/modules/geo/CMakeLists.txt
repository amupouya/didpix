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
        src/coords/detail/rows.hpp
        src/coords/distance.cpp
        src/coords/extrema.cpp
        src/coords/nearest.cpp
        src/coords/permute.cpp
        src/coords/validate.cpp
        src/coords/vector.cpp
    TESTS
        tests/coords/distance.cpp
        tests/coords/extrema.cpp
        tests/coords/nearest.cpp
        tests/coords/permute.cpp
        tests/coords/validate.cpp
        tests/coords/vector.cpp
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
        src/pred/batch.cpp
        src/pred/detail/determinant.hpp
        src/pred/sign.cpp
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
    SOURCES
        src/boxes/clip.cpp
        src/boxes/convert.cpp
        src/boxes/detail/ops.hpp
        src/boxes/measure.cpp
        src/boxes/overlap.cpp
        src/boxes/pairs.cpp
        src/boxes/relations.cpp
        src/boxes/scale.cpp
        src/boxes/validate.cpp
    TESTS
        tests/boxes/clip.cpp
        tests/boxes/convert.cpp
        tests/boxes/measure.cpp
        tests/boxes/overlap.cpp
        tests/boxes/pairs.cpp
        tests/boxes/relations.cpp
        tests/boxes/scale.cpp
        tests/boxes/validate.cpp
        tests/boxes/windows.cpp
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
        src/maps/image.cpp
        src/maps/matrix.cpp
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
        src/frames/pose.cpp
        src/frames/rotation.cpp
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
        src/paths/clip.cpp
        src/paths/detail/metric.hpp
        src/paths/detail/ops.hpp
        src/paths/detail/runs.hpp
        src/paths/distance.cpp
        src/paths/intersect.cpp
        src/paths/length.cpp
        src/paths/membership.cpp
        src/paths/nearest.cpp
        src/paths/project.cpp
        src/paths/simplify.cpp
    TESTS
        tests/paths/clip.cpp
        tests/paths/distance.cpp
        tests/paths/intersect.cpp
        tests/paths/length.cpp
        tests/paths/membership.cpp
        tests/paths/nearest.cpp
        tests/paths/project.cpp
        tests/paths/simplify.cpp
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
        src/camera/lens.cpp
        src/camera/project.cpp
        src/camera/stereo.cpp
    TESTS
        tests/camera/lens.cpp
        tests/camera/stereo.cpp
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
        src/polys/boolean.cpp
        src/polys/contains.cpp
        src/polys/detail/backend.hpp
        src/polys/detail/ops.hpp
        src/polys/measure.cpp
        src/polys/minimum.cpp
        src/polys/overlap.cpp
        src/polys/ring.cpp
        src/polys/validate.cpp
    TESTS
        tests/polys/boolean.cpp
        tests/polys/contains.cpp
        tests/polys/measure.cpp
        tests/polys/minimum.cpp
        tests/polys/overlap.cpp
        tests/polys/ring.cpp
        tests/polys/validate.cpp
)

# Faces, normals, area, ray hits, nearest surface and face-to-voxel correspondence.
didpix_declare(geo.mesh buf geo.coords geo.pred geo.frames geo.grid)
didpix_library(geo.mesh
    PUBLIC geo.coords geo.grid
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/mesh.hpp
    SOURCES
        src/mesh/query.cpp
        src/mesh/surface.cpp
        src/mesh/voxels.cpp
    TESTS
        tests/mesh/query.cpp
        tests/mesh/surface.cpp
        tests/mesh/voxels.cpp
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
        src/obb/corners.cpp
        src/obb/detail/ops.hpp
        src/obb/fit.cpp
        src/obb/overlap.cpp
        src/obb/relations.cpp
        src/obb/validate.cpp
    TESTS
        tests/obb/corners.cpp
        tests/obb/fit.cpp
        tests/obb/overlap.cpp
        tests/obb/relations.cpp
        tests/obb/validate.cpp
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
        src/cuboids/detail/shape.hpp
        src/cuboids/shape.cpp
        src/cuboids/solid.cpp
    TESTS
        tests/cuboids/shape.cpp
        tests/cuboids/solid.cpp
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
        src/warp/detail/map.hpp
        src/warp/path.cpp
        src/warp/region.cpp
        src/warp/spatial.cpp
    TESTS
        tests/warp/path.cpp
        tests/warp/region.cpp
        tests/warp/spatial.cpp
)
