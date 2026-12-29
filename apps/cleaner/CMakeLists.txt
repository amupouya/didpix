# Cleaner | Rank duplicate candidates and quality issues, preview quarantine, recovery and
# synchronized corrections.
didpix_declare(apps.cleaner data media img scene ann pipe)

didpix_library(apps.cleaner
    PUBLIC
        img.quality
        data.group img.hash
        data.change
        data.sample scene.cloud scene.depth
        img.warp media.image media.meta media.probe pipe.map pipe.labels ann.shape
    PRIVATE
    HEADERS
        include/didpix/apps/cleaner/batch.hpp
        include/didpix/apps/cleaner/verify.hpp
        include/didpix/apps/cleaner/encode.hpp
        include/didpix/apps/cleaner/correct.hpp
        include/didpix/apps/cleaner/spatial.hpp
        include/didpix/apps/cleaner/quarantine.hpp
        include/didpix/apps/cleaner/keep.hpp
        include/didpix/apps/cleaner/duplicates.hpp
        include/didpix/apps/cleaner.hpp
        include/didpix/apps/cleaner/quality.hpp
    SOURCES
        src/batch.cpp
        src/verify.cpp
        src/encode.cpp
        src/correct.cpp
        src/spatial.cpp
        src/quarantine.cpp
        src/keep.cpp
        src/duplicates.cpp
        src/quality.cpp
    TESTS
        tests/batch.cpp
        tests/verify.cpp
        tests/encode.cpp
        tests/correct.cpp
        tests/spatial.cpp
        tests/quarantine.cpp
        tests/keep.cpp
        tests/duplicates.cpp
        tests/quality.cpp
)
