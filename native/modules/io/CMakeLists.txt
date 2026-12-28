# Byte ranges, bounded reads, seek, streaming, atomic replacement and file errors. No schemas
# or decisions to overwrite.
didpix_declare(io buf)

didpix_declare(io.range)
didpix_library(io.range
    HEADERS include/didpix/io/range.hpp
    SOURCES src/range.cpp
    TESTS tests/range.cpp
)

didpix_declare(io.file)
didpix_library(io.file
    HEADERS include/didpix/io/file.hpp
    SOURCES src/file.cpp
    TESTS tests/file.cpp
)
