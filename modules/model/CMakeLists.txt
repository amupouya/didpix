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
