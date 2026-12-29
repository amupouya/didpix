# Doctor | Combine evidence into findings, compare baselines, propose repairs and explain split
# leakage.
didpix_declare(apps.doctor data fmt media ann scene geo mask)

didpix_library(apps.doctor
    PUBLIC
        data.sample
        media.probe media.seq fmt.layout fmt.profile
        ann.schema ann.coverage data.snapshot
        ann.shape geo.boxes
        scene.attr scene.calib scene.sensor scene.clock geo.coords ann.track
        data.split data.group
        data.select
    PRIVATE media.image media.tiff geo.obb geo.polys geo.cuboids mask.measure
    HEADERS
        include/didpix/apps/doctor/repair.hpp
        include/didpix/apps/doctor/baseline.hpp
        include/didpix/apps/doctor/leaks.hpp
        include/didpix/apps/doctor/spatial.hpp
        include/didpix/apps/doctor/shapes.hpp
        include/didpix/apps/doctor/labels.hpp
        include/didpix/apps/doctor/files.hpp
        include/didpix/apps/doctor.hpp
        include/didpix/apps/doctor/report.hpp
    SOURCES
        src/repair.cpp
        src/inspection.hpp
        src/baseline.cpp
        src/leaks.cpp
        src/spatial.cpp
        src/shapes.cpp
        src/labels.cpp
        src/files.cpp
        src/report.cpp
    TESTS
        tests/repair.cpp
        tests/baseline.cpp
        tests/leaks.cpp
        tests/spatial.cpp
        tests/shapes.cpp
        tests/labels.cpp
        tests/files.cpp
        tests/report.cpp
)
