# Rings, holes, topology, winding, moments, containment, Boolean operations, clipping and
# overlap.
didpix_declare(geo.polys buf geo.coords geo.pred geo.boxes geo.paths)
didpix_library(geo.polys
    PUBLIC geo.coords geo.boxes
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/polys.hpp
    SOURCES
        src/boolean.cpp
        src/contains.cpp
        src/detail/backend.hpp
        src/detail/ops.hpp
        src/measure.cpp
        src/minimum.cpp
        src/overlap.cpp
        src/ring.cpp
        src/validate.cpp
    TESTS
        tests/boolean.cpp
        tests/contains.cpp
        tests/measure.cpp
        tests/minimum.cpp
        tests/overlap.cpp
        tests/ring.cpp
        tests/validate.cpp
)
