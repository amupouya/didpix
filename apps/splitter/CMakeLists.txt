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
        include/didpix/apps/splitter/time.hpp
        include/didpix/apps/splitter/balance.hpp
        include/didpix/apps/splitter/random.hpp
        include/didpix/apps/splitter/locks.hpp
        include/didpix/apps/splitter/groups.hpp
        include/didpix/apps/splitter.hpp
        include/didpix/apps/splitter/targets.hpp
    SOURCES
        src/time.cpp
        src/balance.cpp
        src/random.cpp
        src/locks.cpp
        src/groups.cpp
        src/targets.cpp
    TESTS
        tests/time.cpp
        tests/balance.cpp
        tests/random.cpp
        tests/locks.cpp
        tests/groups.cpp
        tests/targets.cpp
)
