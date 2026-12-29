# Dataset schema recognition, field mapping, parsing, serialization, supported combinations and
# per-field losses. Never chooses a lossy substitute.
didpix_declare(fmt io data ann scene geo mask)

didpix_declare(fmt.profile)
didpix_library(fmt.profile
    HEADERS include/didpix/fmt/profile.hpp
    SOURCES src/profile.cpp
    TESTS tests/profile.cpp
)
