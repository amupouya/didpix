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

didpix_declare(model.graph model.signature model.meta tensor.layout io.reader)
didpix_library(model.graph
    BACKEND cmake/onnx.cmake
    PUBLIC model.signature model.meta tensor.layout
    PRIVATE io.reader
    HEADERS include/didpix/model/graph.hpp
    SOURCES src/graph.cpp src/graph_weights.cpp src/graph.hpp
    TESTS tests/graph.cpp
)

didpix_declare(model.inspect model.graph model.signature tensor.layout)
didpix_library(model.inspect
    PUBLIC model.graph model.signature tensor.layout
    HEADERS include/didpix/model/inspect.hpp
    SOURCES src/inspect.cpp
    TESTS tests/inspect.cpp
)

didpix_declare(model.compat model.graph model.meta model.signature tensor.layout)
didpix_library(model.compat
    PUBLIC model.graph model.meta model.signature tensor.layout
    HEADERS include/didpix/model/compat.hpp
    SOURCES src/compat.cpp
    TESTS tests/compat.cpp
)
