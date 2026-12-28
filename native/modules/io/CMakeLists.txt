# Byte ranges, bounded reads, seek, streaming, atomic replacement and file errors. No schemas
# or decisions to overwrite.
didpix_declare(io buf)

didpix_declare(io.range)
didpix_library(io.range
    HEADERS include/didpix/io/range.hpp
    SOURCES src/range.cpp
    TESTS tests/range.cpp
)
