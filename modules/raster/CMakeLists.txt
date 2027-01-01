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

didpix_declare(raster.contours geo.polys mask.dense mask.runs mask.tiles mask.regions mask.components)
didpix_library(raster.contours
    PUBLIC geo.polys mask.dense mask.runs mask.tiles
    PRIVATE mask.regions mask.components
    HEADERS include/didpix/raster/contours.hpp
    SOURCES src/contours.cpp
    TESTS tests/contours.cpp
)

didpix_declare(raster.audit geo.polys mask.dense mask.runs mask.tiles raster.contours)
didpix_library(raster.audit
    PUBLIC geo.polys mask.dense mask.runs mask.tiles raster.contours
    HEADERS include/didpix/raster/audit.hpp
    SOURCES src/audit.cpp src/audit_sweep.cpp src/audit_sweep.hpp
    TESTS tests/audit.cpp
)
