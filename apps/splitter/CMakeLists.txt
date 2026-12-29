# Splitter | Choose a seeded allocation under grouping, chronology, class balance and frozen
# holdout constraints.
didpix_declare(apps.splitter data)

didpix_library(apps.splitter
    PUBLIC
        data.sample data.group data.lineage data.split
    HEADERS
        include/didpix/apps/splitter.hpp
        include/didpix/apps/splitter/targets.hpp
        include/didpix/apps/splitter/groups.hpp
        include/didpix/apps/splitter/locks.hpp
        include/didpix/apps/splitter/random.hpp
        include/didpix/apps/splitter/balance.hpp
        include/didpix/apps/splitter/time.hpp
        include/didpix/apps/splitter/allocate.hpp
        include/didpix/apps/splitter/report.hpp
    SOURCES
        src/targets.cpp
        src/groups.cpp
        src/locks.cpp
        src/random.cpp
        src/balance.cpp
        src/time.cpp
        src/allocate.cpp
        src/report.cpp
    TESTS
        tests/targets.cpp
        tests/groups.cpp
        tests/locks.cpp
        tests/random.cpp
        tests/balance.cpp
        tests/time.cpp
        tests/allocate.cpp
        tests/report.cpp
)
