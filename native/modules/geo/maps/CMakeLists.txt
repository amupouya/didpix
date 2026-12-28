# Affine and projective maps, crop, resize, flip, rotation, padding, inversion and point
# mapping. No resampling.
didpix_declare(geo.maps buf geo.coords)
didpix_library(geo.maps
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/maps.hpp
    SOURCES
        src/image.cpp
        src/matrix.cpp
    TESTS
        tests/maps.cpp
)
