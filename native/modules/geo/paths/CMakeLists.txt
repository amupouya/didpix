# Lines, segments and paths, projection, intersection, distance, lengths, nearest, clipping and
# simplification.
didpix_declare(geo.paths buf geo.coords geo.pred geo.boxes)
didpix_library(geo.paths
    PUBLIC geo.coords
    PRIVATE buf geo.pred
    HEADERS
        include/didpix/geo/paths.hpp
    SOURCES
        src/clip.cpp
        src/detail/metric.hpp
        src/detail/ops.hpp
        src/detail/runs.hpp
        src/distance.cpp
        src/intersect.cpp
        src/length.cpp
        src/membership.cpp
        src/nearest.cpp
        src/project.cpp
        src/simplify.cpp
    TESTS
        tests/clip.cpp
        tests/distance.cpp
        tests/intersect.cpp
        tests/length.cpp
        tests/membership.cpp
        tests/nearest.cpp
        tests/project.cpp
        tests/simplify.cpp
)
