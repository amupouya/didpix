# Inference Playground | Bounded detector runs and source-aligned evidence.
didpix_declare(apps.inference media predict data scene ann img)

didpix_library(apps.inference
    PUBLIC
        media.seq media.video media.live media.image media.time img.view scene.sync predict.run
        predict.nms predict.spatial predict.proposal ann.proposal
    HEADERS
        include/didpix/apps/inference.hpp
        include/didpix/apps/inference/source.hpp
    SOURCES
        src/source.cpp
        tests/fixture.hpp
    TESTS
        tests/source.cpp
)
