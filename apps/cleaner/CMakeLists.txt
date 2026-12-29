# Cleaner | Rank duplicate candidates and quality issues, preview quarantine, recovery and
# synchronized corrections.
didpix_declare(apps.cleaner data media img scene ann pipe)

didpix_library(apps.cleaner
    PUBLIC
        data.sample data.group data.change
        img.quality img.hash img.warp
        media.image media.meta media.probe
        scene.cloud scene.depth ann.shape pipe.map pipe.labels
    HEADERS
        include/didpix/apps/cleaner.hpp
        include/didpix/apps/cleaner/quality.hpp
        include/didpix/apps/cleaner/duplicates.hpp
        include/didpix/apps/cleaner/keep.hpp
        include/didpix/apps/cleaner/quarantine.hpp
        include/didpix/apps/cleaner/spatial.hpp
        include/didpix/apps/cleaner/correct.hpp
        include/didpix/apps/cleaner/encode.hpp
        include/didpix/apps/cleaner/verify.hpp
        include/didpix/apps/cleaner/batch.hpp
    SOURCES
        src/quality.cpp
        src/duplicates.cpp
        src/keep.cpp
        src/quarantine.cpp
        src/spatial.cpp
        src/correct.cpp
        src/encode.cpp
        src/verify.cpp
        src/batch.cpp
    TESTS
        tests/quality.cpp
        tests/duplicates.cpp
        tests/keep.cpp
        tests/quarantine.cpp
        tests/spatial.cpp
        tests/correct.cpp
        tests/encode.cpp
        tests/verify.cpp
        tests/batch.cpp
)
