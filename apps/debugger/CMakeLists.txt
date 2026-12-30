# Pipeline Debugger | Compare bounded evidence and trace recorded changes back to pinned sources.
didpix_declare(apps.debugger data pipe tensor ann scene img)

didpix_library(apps.debugger
    PUBLIC
        data.sample pipe.plan pipe.run pipe.graph pipe.map pipe.labels pipe.trace pipe.replay pipe.spatial
        tensor.compare tensor.copy tensor.view img.view ann.policy scene.cloud
    HEADERS
        include/didpix/apps/debugger.hpp
        include/didpix/apps/debugger/session.hpp
        include/didpix/apps/debugger/capture.hpp
        include/didpix/apps/debugger/timeline.hpp
        include/didpix/apps/debugger/object.hpp
        include/didpix/apps/debugger/filter.hpp
        include/didpix/apps/debugger/coords.hpp
        include/didpix/apps/debugger/spatial.hpp
        include/didpix/apps/debugger/diff.hpp
        include/didpix/apps/debugger/branch.hpp
        include/didpix/apps/debugger/replay.hpp
        include/didpix/apps/debugger/case.hpp
        include/didpix/apps/debugger/report.hpp
    SOURCES
        src/session.cpp
        src/capture.cpp
        src/timeline.cpp
        src/object.cpp
        src/filter.cpp
        src/coords.cpp
        src/spatial.cpp
        src/rows.hpp
        src/diff.cpp
        src/branch.cpp
        src/replay.cpp
        src/case.cpp
        src/report.cpp
    TESTS
        tests/session.cpp
        tests/capture.cpp
        tests/timeline.cpp
        tests/object.cpp
        tests/filter.cpp
        tests/coords.cpp
        tests/spatial.cpp
        tests/diff.cpp
        tests/branch.cpp
        tests/replay.cpp
        tests/case.cpp
        tests/report.cpp
)
