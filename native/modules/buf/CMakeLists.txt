# Host buffer contracts depend only on C++20.
didpix_declare(buf)
didpix_library(buf
    HEADERS
        include/didpix/buf.hpp
        include/didpix/buf/size.hpp
        include/didpix/buf/view.hpp
        include/didpix/buf/access.hpp
    SOURCES
        src/size.cpp
        src/view.cpp
    TESTS
        tests/size.cpp
        tests/view.cpp
        tests/access.cpp
)
