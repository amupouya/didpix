# Object identity, class schema, shape attachment, visibility, tracking, coverage, proposals,
# edits, decisions and revision rules. Independent of storage and inference.
didpix_declare(ann geo mask scene)

didpix_declare(ann.attr)
didpix_library(ann.attr
    HEADERS include/didpix/ann/attr.hpp
    SOURCES src/attr.cpp
    TESTS tests/attr.cpp
)
