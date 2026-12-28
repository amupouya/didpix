# Oriented rectangles, canonical forms, corners, exact conversion, explicit fitting, clipping
# and overlap.
didpix_declare(geo.obb buf geo.coords geo.pred geo.boxes geo.polys)
didpix_library(geo.obb
    PUBLIC geo.coords geo.boxes geo.polys
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/obb.hpp
    SOURCES
        src/corners.cpp
        src/detail/ops.hpp
        src/fit.cpp
        src/overlap.cpp
        src/relations.cpp
        src/validate.cpp
    TESTS
        tests/corners.cpp
        tests/fit.cpp
        tests/overlap.cpp
        tests/relations.cpp
        tests/validate.cpp
)
