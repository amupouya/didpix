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

if(DIDPIX_WITH_CUDA)
    set(cuda_provider tensor.cuda)
    set(cuda_source src/backend_cuda.cpp)
    set(cuda_tests tests/backend_cuda.cpp)
    set(cuda_run_tests tests/run_cuda.cpp)
    set(cuda_batch_tests tests/batch_cuda.cpp)
else()
    set(cuda_tests tests/backend_cpu.cpp)
endif()

didpix_declare(model.backend
    model.compat model.graph model.meta tensor.view tensor.layout io.reader ${cuda_provider}
)
didpix_library(model.backend
    BACKEND cmake/ort.cmake
    PUBLIC model.compat model.graph model.meta tensor.view tensor.layout
    PRIVATE io.reader ${cuda_provider}
    HEADERS include/didpix/model/backend.hpp
    SOURCES src/backend.cpp src/backend_ort.cpp src/backend_ort.hpp ${cuda_source}
    TESTS tests/backend.cpp ${cuda_tests}
)

didpix_declare(model.session
    model.backend model.signature model.meta model.graph model.compat tensor.view io.reader
)
didpix_library(model.session
    PUBLIC model.backend model.signature model.meta model.graph model.compat tensor.view
    PRIVATE io.reader
    HEADERS include/didpix/model/session.hpp
    SOURCES src/session.cpp
    TESTS tests/session.cpp
)

didpix_declare(model.bind model.signature tensor.view tensor.layout)
didpix_library(model.bind
    PUBLIC model.signature tensor.view tensor.layout
    HEADERS include/didpix/model/bind.hpp
    SOURCES src/bind.cpp
    TESTS tests/bind.cpp
)

didpix_declare(model.run
    model.session model.bind model.backend tensor.view io.reader model.graph model.meta
    tensor.layout
)
didpix_library(model.run
    PUBLIC model.session model.bind model.backend tensor.view
    PRIVATE io.reader model.graph model.meta tensor.layout
    HEADERS include/didpix/model/run.hpp include/didpix/model/invocation.hpp
    SOURCES src/run.cpp
    TESTS tests/run.cpp ${cuda_run_tests}
)

didpix_declare(model.batch
    model.run model.bind model.session tensor.view tensor.slice tensor.layout model.graph model.meta
    model.backend io.reader
)
didpix_library(model.batch
    PUBLIC model.run model.bind model.session tensor.view
    PRIVATE tensor.slice tensor.layout model.graph model.meta model.backend io.reader
    HEADERS include/didpix/model/batch.hpp
    SOURCES src/batch.cpp
    TESTS tests/batch.cpp ${cuda_batch_tests}
)

if(DIDPIX_WITH_CUDA)
    didpix_declare(model.cuda
        model.session model.backend model.bind tensor.cuda model.signature tensor.layout
        tensor.view model.graph model.meta io.reader
    )
    didpix_library(model.cuda
        PUBLIC model.session model.backend model.bind tensor.cuda
        PRIVATE model.signature tensor.layout tensor.view model.graph model.meta io.reader
        HEADERS include/didpix/model/cuda.hpp
        SOURCES src/cuda.cpp
        TESTS tests/cuda.cpp
    )
endif()
