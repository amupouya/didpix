# Map complete shapes, preserve input indices and report exact versus enclosing results. Pixel
# and mask resampling remain outside geo.
didpix_declare(geo.warp buf geo.coords geo.boxes geo.paths geo.polys geo.obb geo.maps geo.frames geo.cuboids)
didpix_library(geo.warp
    PUBLIC geo.coords geo.maps geo.boxes geo.obb geo.paths geo.polys geo.frames geo.cuboids
    PRIVATE buf
    HEADERS
        include/didpix/geo/warp.hpp
    SOURCES
        src/detail/map.hpp
        src/path.cpp
        src/region.cpp
        src/spatial.cpp
    TESTS
        tests/path.cpp
        tests/region.cpp
        tests/spatial.cpp
)
