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

didpix_declare(io.reader io.file io.range buf)
didpix_library(io.reader
    PUBLIC io.file io.range
    PRIVATE buf
    HEADERS include/didpix/io/reader.hpp
    SOURCES src/reader.cpp
    TESTS tests/reader.cpp
)

didpix_declare(io.stream io.reader)
didpix_library(io.stream
    PUBLIC io.reader
    HEADERS include/didpix/io/stream.hpp
    SOURCES src/stream.cpp
    TESTS tests/stream.cpp
)

didpix_declare(io.atomic io.stream)
didpix_library(io.atomic
    PUBLIC io.stream
    HEADERS include/didpix/io/atomic.hpp
    SOURCES src/atomic.cpp
    TESTS tests/atomic.cpp
)
