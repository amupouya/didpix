# Samples, selections, groups, dataset snapshots, lineage, split constraints and changesets.
# Holds stable references to media. No decoding, SQL or transport.
didpix_declare(data ann scene)

didpix_declare(data.sample ann.object ann.schema ann.coverage scene.sensor scene.clock)
didpix_library(data.sample
    PUBLIC ann.object ann.schema ann.coverage scene.sensor scene.clock
    HEADERS include/didpix/data/sample.hpp
    SOURCES src/sample.cpp
    TESTS tests/sample.cpp
)

didpix_declare(data.snapshot data.sample)
didpix_library(data.snapshot
    PUBLIC data.sample
    HEADERS include/didpix/data/snapshot.hpp
    SOURCES src/snapshot.cpp
    TESTS tests/snapshot.cpp
)

didpix_declare(data.select data.sample data.snapshot)
didpix_library(data.select
    PUBLIC data.sample data.snapshot
    HEADERS include/didpix/data/select.hpp
    SOURCES src/select.cpp
    TESTS tests/select.cpp
)

didpix_declare(data.group data.sample)
didpix_library(data.group
    PUBLIC data.sample
    HEADERS include/didpix/data/group.hpp
    SOURCES src/group.cpp
    TESTS tests/group.cpp
)

didpix_declare(data.lineage data.sample)
didpix_library(data.lineage
    PUBLIC data.sample
    HEADERS include/didpix/data/lineage.hpp
    SOURCES src/lineage.cpp
    TESTS tests/lineage.cpp
)

didpix_declare(data.split data.sample data.group data.lineage)
didpix_library(data.split
    PUBLIC data.sample data.group data.lineage
    HEADERS include/didpix/data/split.hpp
    SOURCES src/split.cpp
    TESTS tests/split.cpp
)

didpix_declare(data.stats data.sample data.snapshot data.select)
didpix_library(data.stats
    PUBLIC data.sample data.snapshot data.select
    HEADERS include/didpix/data/stats.hpp
    SOURCES src/stats.cpp
    TESTS tests/stats.cpp
)

didpix_declare(data.diff data.sample data.snapshot)
didpix_library(data.diff
    PUBLIC data.sample data.snapshot
    HEADERS include/didpix/data/diff.hpp
    SOURCES src/diff.cpp
    TESTS tests/diff.cpp
)

didpix_declare(data.change data.sample data.snapshot data.group data.lineage data.split data.diff)
didpix_library(data.change
    PUBLIC data.sample data.snapshot data.group data.lineage data.split data.diff
    HEADERS include/didpix/data/change.hpp
    SOURCES src/change.cpp
    TESTS tests/change.cpp
)
