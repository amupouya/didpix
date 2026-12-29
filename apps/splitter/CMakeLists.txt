# Splitter | Choose a seeded allocation under grouping, chronology, class balance and frozen
# holdout constraints.
didpix_declare(apps.splitter data)

didpix_library(apps.splitter
    PUBLIC
        data.sample
    PRIVATE
    HEADERS
        include/didpix/apps/splitter.hpp
        include/didpix/apps/splitter/targets.hpp
    SOURCES
        src/targets.cpp
    TESTS
        tests/targets.cpp
)
