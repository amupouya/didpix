# Units, axes, handedness, rigid poses, composition, inverse and interpolation at a given time.
# No sensor selection.
didpix_declare(geo.frames buf geo.coords)
didpix_library(geo.frames
    PUBLIC geo.coords
    PRIVATE buf
    HEADERS
        include/didpix/geo/frames.hpp
    SOURCES
        src/pose.cpp
        src/rotation.cpp
    TESTS
        tests/frames.cpp
)
