# Pipeline Debugger | Compare bounded evidence and trace recorded changes back to pinned sources.
didpix_declare(apps.debugger data pipe tensor ann scene img)

didpix_library(apps.debugger
    PUBLIC
        data.sample pipe.run pipe.graph pipe.map pipe.labels pipe.trace pipe.replay
        tensor.compare tensor.copy tensor.view img.view ann.policy scene.cloud
    HEADERS
        include/didpix/apps/debugger.hpp
        include/didpix/apps/debugger/session.hpp
    SOURCES
        src/session.cpp
    TESTS
        tests/session.cpp
)
