# Playground | Edit deterministic operations and compare previews with original-source replay.
didpix_declare(apps.playground data media pipe img scene)

didpix_library(apps.playground
    PUBLIC
        data.sample pipe.image pipe.plan pipe.map pipe.labels pipe.spatial
        img.view img.warp img.prep img.tone img.morph img.hist scene.calib scene.cloud scene.depth
    HEADERS
        include/didpix/apps/playground.hpp
        include/didpix/apps/playground/recipe.hpp
    SOURCES
        src/recipe.cpp
    TESTS
        tests/recipe.cpp
)
