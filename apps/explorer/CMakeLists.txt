# Explorer | Detect ambiguity, request pages and visible previews, rank similarity and pass a
# selection.
didpix_declare(apps.explorer data fmt media img ann scene)

didpix_library(apps.explorer
    PUBLIC
        data.sample data.snapshot data.select data.diff data.stats
        fmt.layout fmt.profile
        media.image media.meta media.probe media.seq media.tiff
        img.view img.hash ann.coverage ann.object ann.shape scene.attr scene.cloud
    PRIVATE img.warp
    HEADERS
        include/didpix/apps/explorer.hpp
        include/didpix/apps/explorer/page.hpp
        include/didpix/apps/explorer/inventory.hpp
        include/didpix/apps/explorer/preview.hpp
        include/didpix/apps/explorer/search.hpp
        include/didpix/apps/explorer/handoff.hpp
    SOURCES
        src/page.cpp
        src/inventory.cpp
        src/preview.cpp
        src/cloud.cpp
        src/search.cpp
        src/handoff.cpp
    TESTS
        tests/page.cpp
        tests/inventory.cpp
        tests/preview.cpp
        tests/cloud.cpp
        tests/search.cpp
        tests/handoff.cpp
)
