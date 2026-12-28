# Host buffer contracts depend only on C++20.
didpix_declare(buf)
didpix_library(buf
    HEADERS
        include/didpix/buf.hpp
        include/didpix/buf/size.hpp
    SOURCES
        src/size.cpp
    TESTS
        tests/size.cpp
)
