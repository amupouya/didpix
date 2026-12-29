# Cleaner | Rank duplicate candidates and quality issues, preview quarantine, recovery and
# synchronized corrections.
didpix_declare(apps.cleaner data media img scene ann pipe)

didpix_library(apps.cleaner
    PUBLIC
        img.quality
    PRIVATE
    HEADERS
        include/didpix/apps/cleaner.hpp
        include/didpix/apps/cleaner/quality.hpp
    SOURCES
        src/quality.cpp
    TESTS
        tests/quality.cpp
)
