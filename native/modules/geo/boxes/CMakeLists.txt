# Axis-aligned representations, conversion, scaling, validation, measurement, clipping,
# containment, bounds, overlap and bounded pair queries. No polygon engine.
didpix_declare(geo.boxes buf geo.coords)
didpix_library(geo.boxes
    PRIVATE buf
    HEADERS
        include/didpix/geo/boxes.hpp
    SOURCES
        src/clip.cpp
        src/convert.cpp
        src/detail/ops.hpp
        src/measure.cpp
        src/overlap.cpp
        src/pairs.cpp
        src/relations.cpp
        src/scale.cpp
        src/validate.cpp
    TESTS
        tests/clip.cpp
        tests/convert.cpp
        tests/measure.cpp
        tests/overlap.cpp
        tests/pairs.cpp
        tests/relations.cpp
        tests/scale.cpp
        tests/validate.cpp
        tests/windows.cpp
)
