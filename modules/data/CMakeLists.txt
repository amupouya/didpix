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
