# Typed stage order, sampled parameters, combined transforms, replay, source maps and bounded
# traces. Each mathematical or pixel operation stays with its provider.
didpix_declare(pipe buf tensor geo mask raster img scene ann)

didpix_declare(pipe.graph)
didpix_library(pipe.graph
    HEADERS include/didpix/pipe/graph.hpp
    SOURCES src/graph.cpp
    TESTS tests/graph.cpp
)

didpix_declare(pipe.sample)
didpix_library(pipe.sample
    HEADERS include/didpix/pipe/sample.hpp
    SOURCES src/sample.cpp
    TESTS tests/sample.cpp
)

didpix_declare(pipe.map geo.coords geo.maps geo.frames geo.boxes)
didpix_library(pipe.map
    PUBLIC geo.coords geo.maps geo.frames geo.boxes
    HEADERS include/didpix/pipe/map.hpp
    SOURCES src/map.cpp
    TESTS tests/map.cpp
)
