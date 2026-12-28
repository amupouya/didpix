# Faces, normals, area, ray hits, nearest surface and face-to-voxel correspondence.
didpix_declare(geo.mesh buf geo.coords geo.pred geo.frames geo.grid)
didpix_library(geo.mesh
    PUBLIC geo.coords geo.grid
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/mesh.hpp
    SOURCES
        src/query.cpp
        src/surface.cpp
        src/voxels.cpp
    TESTS
        tests/query.cpp
        tests/surface.cpp
        tests/voxels.cpp
)
