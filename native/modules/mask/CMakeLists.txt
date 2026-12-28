# Discrete occupancy, runs, tiles, regions, connectivity, pixel counts and set operations. No
# objects, file formats or polygon types.
didpix_declare(mask buf)

didpix_declare(mask.dense buf)
didpix_library(mask.dense
    PUBLIC buf
    HEADERS
        include/didpix/mask/dense.hpp
    SOURCES
        src/dense/domain.cpp
        src/dense/view.cpp
    TESTS
        tests/dense.cpp
)

didpix_declare(mask.runs mask.dense buf)
didpix_library(mask.runs
    PUBLIC mask.dense
    PRIVATE buf
    HEADERS
        include/didpix/mask/runs.hpp
    SOURCES
        src/runs/decode.cpp
        src/runs/runs.cpp
    TESTS
        tests/runs.cpp
)

didpix_declare(mask.tiles mask.dense mask.runs)
didpix_library(mask.tiles
    PUBLIC mask.dense mask.runs
    HEADERS
        include/didpix/mask/tiles.hpp
    SOURCES
        src/tiles.cpp
    TESTS
        tests/tiles.cpp
)

didpix_declare(mask.regions mask.dense mask.runs mask.tiles buf)
didpix_library(mask.regions
    PUBLIC mask.dense mask.runs mask.tiles
    PRIVATE buf
    HEADERS
        include/didpix/mask/regions.hpp
    SOURCES
        src/regions.cpp
    TESTS
        tests/regions.cpp
)

didpix_declare(mask.ops mask.dense mask.runs buf)
didpix_library(mask.ops
    PUBLIC mask.dense mask.runs
    PRIVATE buf
    HEADERS
        include/didpix/mask/ops.hpp
    SOURCES
        src/ops.cpp
    TESTS
        tests/ops.cpp
)

didpix_declare(mask.edit mask.dense mask.runs mask.tiles mask.ops)
didpix_library(mask.edit
    PUBLIC mask.dense mask.runs mask.tiles
    PRIVATE mask.ops
    HEADERS
        include/didpix/mask/edit.hpp
    SOURCES
        src/edit/brush.cpp
        src/edit/patch.cpp
    TESTS
        tests/edit/brush.cpp
        tests/edit/patch.cpp
)

didpix_declare(mask.measure mask.dense mask.runs mask.tiles)
didpix_library(mask.measure
    PUBLIC mask.dense mask.runs mask.tiles
    HEADERS
        include/didpix/mask/measure.hpp
    SOURCES
        src/measure.cpp
    TESTS
        tests/measure.cpp
)

didpix_declare(mask.components mask.dense mask.runs mask.tiles mask.measure buf mask.regions)
didpix_library(mask.components
    PUBLIC mask.dense mask.runs mask.tiles mask.measure buf
    PRIVATE mask.regions
    HEADERS
        include/didpix/mask/components.hpp
    SOURCES
        src/components.cpp
    TESTS
        tests/components.cpp
)

didpix_declare(mask.overlap mask.dense mask.runs mask.tiles mask.ops mask.measure mask.regions buf)
didpix_library(mask.overlap
    PUBLIC mask.dense mask.runs mask.tiles
    PRIVATE mask.ops mask.measure mask.regions buf
    HEADERS
        include/didpix/mask/overlap.hpp
    SOURCES
        src/overlap.cpp
    TESTS
        tests/overlap.cpp
)
