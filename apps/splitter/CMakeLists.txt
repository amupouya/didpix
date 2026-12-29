# Splitter | Choose a seeded allocation under grouping, chronology, class balance and frozen
# holdout constraints.
didpix_declare(apps.splitter data)

didpix_library(apps.splitter
    PUBLIC
        data.sample
        data.group
        data.split data.lineage
    PRIVATE
    HEADERS
        include/didpix/apps/splitter/locks.hpp
        include/didpix/apps/splitter/groups.hpp
        include/didpix/apps/splitter.hpp
        include/didpix/apps/splitter/targets.hpp
    SOURCES
        src/locks.cpp
        src/groups.cpp
        src/targets.cpp
    TESTS
        tests/locks.cpp
        tests/groups.cpp
        tests/targets.cpp
)
