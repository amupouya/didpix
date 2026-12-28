# The boundary between shapes and occupied cells. Sampling, contours, seams, holes and optional
# conversion loss. Neither input domain calls back.
didpix_declare(raster buf geo mask)

didpix_declare(raster.fill geo.polys geo.pred mask.dense mask.runs)
didpix_library(raster.fill
    PUBLIC geo.polys mask.dense mask.runs
    PRIVATE geo.pred
    HEADERS include/didpix/raster/fill.hpp
    SOURCES src/fill.cpp
    TESTS tests/fill.cpp
)
