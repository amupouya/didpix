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
