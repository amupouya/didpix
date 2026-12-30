# Augmentor | Sample, replay and audit synchronized variations.
didpix_declare(apps.augmentor data media pipe ann scene)

didpix_library(apps.augmentor
    PUBLIC
        data.sample pipe.image pipe.sample pipe.replay pipe.labels pipe.spatial
        ann.policy scene.cloud scene.sync
    HEADERS
        include/didpix/apps/augmentor.hpp
        include/didpix/apps/augmentor/recipe.hpp
    SOURCES
        src/recipe.cpp
    TESTS
        tests/recipe.cpp
)
