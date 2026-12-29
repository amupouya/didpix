# Cleaner | Rank duplicate candidates and quality issues, preview quarantine, recovery and
# synchronized corrections.
didpix_declare(apps.cleaner data media img scene ann pipe)

didpix_library(apps.cleaner
    PUBLIC
        img.quality
        data.group img.hash
        data.change
        data.sample scene.cloud scene.depth
    PRIVATE
    HEADERS
        include/didpix/apps/cleaner/spatial.hpp
        include/didpix/apps/cleaner/quarantine.hpp
        include/didpix/apps/cleaner/keep.hpp
        include/didpix/apps/cleaner/duplicates.hpp
        include/didpix/apps/cleaner.hpp
        include/didpix/apps/cleaner/quality.hpp
    SOURCES
        src/spatial.cpp
        src/quarantine.cpp
        src/keep.cpp
        src/duplicates.cpp
        src/quality.cpp
    TESTS
        tests/spatial.cpp
        tests/quarantine.cpp
        tests/keep.cpp
        tests/duplicates.cpp
        tests/quality.cpp
)
