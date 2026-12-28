# 2D and 3D point, vector and coordinate conventions, finite checks, presence, distance,
# extrema, nearest and permutation.
didpix_declare(geo.coords buf)
didpix_library(geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/coords.hpp
    SOURCES
        src/detail/rows.hpp
        src/distance.cpp
        src/extrema.cpp
        src/nearest.cpp
        src/permute.cpp
        src/validate.cpp
        src/vector.cpp
    TESTS
        tests/distance.cpp
        tests/extrema.cpp
        tests/nearest.cpp
        tests/permute.cpp
        tests/validate.cpp
        tests/vector.cpp
)
