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
