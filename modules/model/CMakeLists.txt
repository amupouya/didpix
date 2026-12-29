# Model metadata, signatures, runtime sessions, batched execution and raw tensor results. A
# model can be inspected without running it. No detection classes or accepted labels.
didpix_declare(model io tensor)

didpix_declare(model.signature tensor.layout)
didpix_library(model.signature
    PUBLIC tensor.layout
    HEADERS include/didpix/model/signature.hpp
    SOURCES src/signature.cpp
    TESTS tests/signature.cpp
)

didpix_declare(model.meta io.reader io.range)
didpix_library(model.meta
    BACKEND cmake/digest.cmake
    PUBLIC io.reader io.range
    HEADERS include/didpix/model/meta.hpp
    SOURCES src/meta.cpp
    TESTS tests/meta.cpp
)
