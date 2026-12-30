# Playground | Edit deterministic operations and compare previews with original-source replay.
didpix_declare(apps.playground data media pipe img scene)

didpix_library(apps.playground
    PUBLIC
        data.sample pipe.image pipe.plan pipe.map pipe.labels pipe.spatial
        img.view img.warp img.prep img.tone img.morph img.hist scene.calib scene.cloud scene.depth
    HEADERS
        include/didpix/apps/playground.hpp
        include/didpix/apps/playground/recipe.hpp
        include/didpix/apps/playground/plan.hpp
        include/didpix/apps/playground/run.hpp
        include/didpix/apps/playground/preview.hpp
        include/didpix/apps/playground/diff.hpp
        include/didpix/apps/playground/labels.hpp
        include/didpix/apps/playground/spatial.hpp
        include/didpix/apps/playground/align.hpp
        include/didpix/apps/playground/preset.hpp
        include/didpix/apps/playground/export.hpp
        include/didpix/apps/playground/batch.hpp
        include/didpix/apps/playground/output.hpp
    SOURCES
        src/recipe.cpp
        src/plan.cpp
        src/run.cpp
        src/preview.cpp
        src/diff.cpp
        src/labels.cpp
        src/spatial.cpp
        src/align.cpp
        src/preset.cpp
        src/export.cpp
        src/batch.cpp
        src/output.cpp
    TESTS
        tests/recipe.cpp
        tests/plan.cpp
        tests/run.cpp
        tests/preview.cpp
        tests/diff.cpp
        tests/labels.cpp
        tests/spatial.cpp
        tests/align.cpp
        tests/preset.cpp
        tests/export.cpp
        tests/batch.cpp
        tests/output.cpp
)
