# Augmentor | Sample, replay and audit synchronized variations.
didpix_declare(apps.augmentor data media pipe ann scene)

didpix_library(apps.augmentor
    PUBLIC
        data.sample pipe.image pipe.sample pipe.replay pipe.labels pipe.spatial
        ann.policy scene.cloud scene.sync
    HEADERS
        include/didpix/apps/augmentor.hpp
        include/didpix/apps/augmentor/recipe.hpp
        include/didpix/apps/augmentor/sample.hpp
        include/didpix/apps/augmentor/replay.hpp
        include/didpix/apps/augmentor/image.hpp
        include/didpix/apps/augmentor/labels.hpp
        include/didpix/apps/augmentor/policy.hpp
        include/didpix/apps/augmentor/report.hpp
        include/didpix/apps/augmentor/batch.hpp
        include/didpix/apps/augmentor/spatial.hpp
        include/didpix/apps/augmentor/dropout.hpp
        include/didpix/apps/augmentor/synthetic.hpp
        include/didpix/apps/augmentor/export.hpp
    SOURCES
        src/recipe.cpp
        src/sample.cpp
        src/replay.cpp
        src/image.cpp
        src/labels.cpp
        src/policy.cpp
        src/report.cpp
        src/batch.cpp
        src/spatial.cpp
        src/dropout.cpp
        src/synthetic.cpp
        src/export.cpp
    TESTS
        tests/recipe.cpp
        tests/sample.cpp
        tests/replay.cpp
        tests/image.cpp
        tests/labels.cpp
        tests/policy.cpp
        tests/report.cpp
        tests/batch.cpp
        tests/spatial.cpp
        tests/dropout.cpp
        tests/synthetic.cpp
        tests/export.cpp
)
