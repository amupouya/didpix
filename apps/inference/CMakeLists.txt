# Inference Playground | Bounded detector runs and source-aligned evidence.
didpix_declare(apps.inference media predict data scene ann img)

didpix_library(apps.inference
    PUBLIC
        media.seq media.video media.live media.image media.time img.view scene.sync scene.calib predict.run
        predict.nms predict.spatial predict.proposal ann.proposal
    HEADERS
        include/didpix/apps/inference.hpp
        include/didpix/apps/inference/source.hpp
        include/didpix/apps/inference/sample.hpp
        include/didpix/apps/inference/stream.hpp
        include/didpix/apps/inference/timing.hpp
        include/didpix/apps/inference/run.hpp
        include/didpix/apps/inference/tune.hpp
        include/didpix/apps/inference/tiles.hpp
        include/didpix/apps/inference/compare.hpp
        include/didpix/apps/inference/overlay.hpp
        include/didpix/apps/inference/spatial.hpp
        include/didpix/apps/inference/evidence.hpp
        include/didpix/apps/inference/handoff.hpp
    SOURCES
        src/source.cpp
        src/sample.cpp
        src/stream.cpp
        src/timing.cpp
        src/run.cpp
        src/dispatch.hpp
        src/tune.cpp
        src/tiles.cpp
        src/compare.cpp
        src/overlay.cpp
        src/spatial.cpp
        src/evidence.cpp
        src/handoff.cpp
        tests/fixture.hpp
    TESTS
        tests/source.cpp
        tests/sample.cpp
        tests/stream.cpp
        tests/timing.cpp
        tests/run.cpp
        tests/tune.cpp
        tests/tiles.cpp
        tests/compare.cpp
        tests/overlay.cpp
        tests/spatial.cpp
        tests/evidence.cpp
        tests/handoff.cpp
)
