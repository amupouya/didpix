# Explorer | Detect ambiguity, request pages and visible previews, rank similarity and pass a
# selection.
didpix_declare(apps.explorer data fmt media img ann scene)

didpix_library(apps.explorer
    PUBLIC data.sample data.snapshot data.select ann.coverage fmt.layout fmt.profile data.diff
    HEADERS
        include/didpix/apps/explorer/inventory.hpp
        include/didpix/apps/explorer.hpp
        include/didpix/apps/explorer/page.hpp
    SOURCES
        src/inventory.cpp
        src/page.cpp
    TESTS
        tests/inventory.cpp
        tests/page.cpp
)
