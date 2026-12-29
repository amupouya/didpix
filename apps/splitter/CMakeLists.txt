# Splitter | Choose a seeded allocation under grouping, chronology, class balance and frozen
# holdout constraints.
didpix_declare(apps.splitter data)

didpix_library(apps.splitter
    PUBLIC
        data.sample
        data.group
    PRIVATE
    HEADERS
        include/didpix/apps/splitter/groups.hpp
        include/didpix/apps/splitter.hpp
        include/didpix/apps/splitter/targets.hpp
    SOURCES
        src/groups.cpp
        src/targets.cpp
    TESTS
        tests/groups.cpp
        tests/targets.cpp
)
