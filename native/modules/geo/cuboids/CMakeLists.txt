# Full 3D orientation, volume, containment, plane clipping, footprint, intersection and
# overlap. A yaw-only shortcut never stands in for general rotation.
didpix_declare(geo.cuboids buf geo.coords geo.pred geo.frames geo.polys)
didpix_library(geo.cuboids
    PUBLIC geo.coords geo.frames geo.polys
    PRIVATE geo.pred buf
    HEADERS
        include/didpix/geo/cuboids.hpp
    SOURCES
        src/detail/shape.hpp
        src/shape.cpp
        src/solid.cpp
    TESTS
        tests/shape.cpp
        tests/solid.cpp
)
