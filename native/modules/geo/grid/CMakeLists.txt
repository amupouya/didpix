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
