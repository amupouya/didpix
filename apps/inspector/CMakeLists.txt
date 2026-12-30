# Model Inspector | Offline ONNX evidence, explicit contracts and optional execution.
didpix_declare(apps.inspector model tensor)

if(DIDPIX_WITH_CUDA)
    set(trial_cuda tests/trial_cuda.cpp)
endif()

didpix_library(apps.inspector
    PUBLIC
        model.meta model.graph model.signature model.inspect model.compat
        model.backend model.bind model.session model.run
        tensor.layout tensor.view tensor.compare tensor.cast
    HEADERS
        include/didpix/apps/inspector.hpp
        include/didpix/apps/inspector/artifact.hpp
        include/didpix/apps/inspector/files.hpp
        include/didpix/apps/inspector/ports.hpp
        include/didpix/apps/inspector/graph.hpp
        include/didpix/apps/inspector/quant.hpp
        include/didpix/apps/inspector/memory.hpp
        include/didpix/apps/inspector/adapter.hpp
        include/didpix/apps/inspector/spatial.hpp
        include/didpix/apps/inspector/compat.hpp
        include/didpix/apps/inspector/trial.hpp
        include/didpix/apps/inspector/parity.hpp
        include/didpix/apps/inspector/report.hpp
    SOURCES
        src/artifact.cpp
        src/files.cpp
        src/ports.cpp
        src/graph.cpp
        src/quant.cpp
        src/memory.cpp
        src/adapter.cpp
        src/spatial.cpp
        src/compat.cpp
        src/trial.cpp
        src/parity.cpp
        src/report.cpp
        tests/fixture.hpp
    TESTS
        tests/artifact.cpp
        tests/files.cpp
        tests/ports.cpp
        tests/graph.cpp
        tests/quant.cpp
        tests/memory.cpp
        tests/adapter.cpp
        tests/spatial.cpp
        tests/compat.cpp
        tests/trial.cpp
        ${trial_cuda}
        tests/parity.cpp
        tests/report.cpp
)
