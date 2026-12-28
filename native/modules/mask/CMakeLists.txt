# Discrete occupancy, runs, tiles, regions, connectivity, pixel counts and set operations. No
# objects, file formats or polygon types.
didpix_declare(mask buf)

didpix_declare(mask.dense buf)
didpix_library(mask.dense
    PUBLIC buf
    HEADERS
        include/didpix/mask/dense.hpp
    SOURCES
        src/dense.cpp
        src/domain.cpp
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
        src/decode.cpp
        src/runs.cpp
    TESTS
        tests/runs.cpp
)
