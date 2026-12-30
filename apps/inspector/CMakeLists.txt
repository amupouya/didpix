# Model Inspector | Offline ONNX evidence, explicit contracts and optional execution.
didpix_declare(apps.inspector model tensor)

didpix_library(apps.inspector
    PUBLIC
        model.meta model.graph model.signature model.inspect model.compat
        model.backend model.bind model.session model.run
        tensor.layout tensor.view tensor.compare tensor.cast
    HEADERS
        include/didpix/apps/inspector.hpp
        include/didpix/apps/inspector/artifact.hpp
    SOURCES
        src/artifact.cpp
        tests/fixture.hpp
    TESTS
        tests/artifact.cpp
)
