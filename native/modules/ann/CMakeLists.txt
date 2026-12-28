# Object identity, class schema, shape attachment, visibility, tracking, coverage, proposals,
# edits, decisions and revision rules. Independent of storage and inference.
didpix_declare(ann geo mask scene)

didpix_declare(ann.attr)
didpix_library(ann.attr
    HEADERS include/didpix/ann/attr.hpp
    SOURCES src/attr.cpp
    TESTS tests/attr.cpp
)

didpix_declare(ann.schema ann.attr)
didpix_library(ann.schema
    PUBLIC ann.attr
    HEADERS include/didpix/ann/schema.hpp
    SOURCES src/schema.cpp src/schema_preview.cpp
    TESTS tests/schema.cpp tests/schema_preview.cpp
)

didpix_declare(ann.object ann.attr ann.schema)
didpix_library(ann.object
    PUBLIC ann.attr ann.schema
    HEADERS include/didpix/ann/object.hpp
    SOURCES src/object.cpp
    TESTS tests/object.cpp
)
