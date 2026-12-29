# Explorer | Detect ambiguity, request pages and visible previews, rank similarity and pass a
# selection.
didpix_declare(apps.explorer data fmt media img ann scene)

didpix_library(apps.explorer
    PUBLIC data.sample data.snapshot data.select ann.coverage fmt.layout fmt.profile data.diff media.image media.meta media.probe media.seq media.tiff img.view ann.shape scene.attr scene.cloud data.stats img.hash ann.object
    PRIVATE img.warp
    HEADERS
        include/didpix/apps/explorer/search.hpp
        include/didpix/apps/explorer/preview.hpp
        include/didpix/apps/explorer/inventory.hpp
        include/didpix/apps/explorer.hpp
        include/didpix/apps/explorer/page.hpp
    SOURCES
        src/search.cpp
        src/preview.cpp
        src/cloud.cpp
        src/inventory.cpp
        src/page.cpp
    TESTS
        tests/search.cpp
        tests/preview.cpp
        tests/cloud.cpp
        tests/inventory.cpp
        tests/page.cpp
)
