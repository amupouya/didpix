# PixelProbe | Infer effective preprocessing and check versioned evidence.
didpix_declare(apps.probe media tensor img geo scene pipe)

didpix_library(apps.probe
    PUBLIC
        img.prep img.view img.warp geo.maps geo.camera geo.grid media.array
        tensor.view tensor.layout tensor.slice tensor.compare tensor.cast tensor.copy tensor.quant
    HEADERS
        include/didpix/apps/probe.hpp
        include/didpix/apps/probe/target.hpp
        include/didpix/apps/probe/capture.hpp
        include/didpix/apps/probe/layout.hpp
        include/didpix/apps/probe/geometry.hpp
        include/didpix/apps/probe/affine.hpp
        include/didpix/apps/probe/infer.hpp
        include/didpix/apps/probe/diff.hpp
        include/didpix/apps/probe/spatial.hpp
        include/didpix/apps/probe/profile.hpp
        include/didpix/apps/probe/check.hpp
        include/didpix/apps/probe/export.hpp
        include/didpix/apps/probe/report.hpp
    SOURCES
        src/target.cpp
        src/capture.cpp
        src/layout.cpp
        src/geometry.cpp
        src/affine.cpp
        src/infer.cpp
        src/diff.cpp
        src/spatial.cpp
        src/profile.cpp
        src/check.cpp
        src/export.cpp
        src/report.cpp
    TESTS
        tests/target.cpp
        tests/capture.cpp
        tests/layout.cpp
        tests/geometry.cpp
        tests/affine.cpp
        tests/infer.cpp
        tests/diff.cpp
        tests/spatial.cpp
        tests/profile.cpp
        tests/check.cpp
        tests/export.cpp
        tests/report.cpp
)
