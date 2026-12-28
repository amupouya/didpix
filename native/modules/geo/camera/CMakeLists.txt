# Intrinsics, distortion, rectification, projection, rays, triangulation, metric depth,
# disparity and residuals.
didpix_declare(geo.camera buf geo.coords geo.frames geo.maps)
didpix_library(geo.camera
    PUBLIC geo.coords geo.maps geo.frames
    PRIVATE buf
    HEADERS
        include/didpix/geo/camera.hpp
    SOURCES
        src/lens.cpp
        src/project.cpp
        src/stereo.cpp
    TESTS
        tests/lens.cpp
        tests/stereo.cpp
)
