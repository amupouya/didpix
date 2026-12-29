# Doctor | Combine evidence into findings, compare baselines, propose repairs and explain split
# leakage.
didpix_declare(apps.doctor data fmt media ann scene geo mask)

didpix_library(apps.doctor
    PUBLIC
        data.sample data.snapshot data.select data.group data.split
        fmt.layout fmt.profile media.probe media.seq
        ann.schema ann.coverage ann.shape ann.track
        scene.attr scene.calib scene.sensor scene.clock geo.coords geo.boxes
    PRIVATE
        media.image media.tiff geo.obb geo.polys geo.cuboids mask.measure
    HEADERS
        include/didpix/apps/doctor.hpp
        include/didpix/apps/doctor/report.hpp
        include/didpix/apps/doctor/files.hpp
        include/didpix/apps/doctor/labels.hpp
        include/didpix/apps/doctor/shapes.hpp
        include/didpix/apps/doctor/spatial.hpp
        include/didpix/apps/doctor/leaks.hpp
        include/didpix/apps/doctor/baseline.hpp
        include/didpix/apps/doctor/repair.hpp
    SOURCES
        src/inspection.hpp
        src/report.cpp
        src/files.cpp
        src/labels.cpp
        src/shapes.cpp
        src/spatial.cpp
        src/leaks.cpp
        src/baseline.cpp
        src/repair.cpp
    TESTS
        tests/report.cpp
        tests/files.cpp
        tests/labels.cpp
        tests/shapes.cpp
        tests/spatial.cpp
        tests/leaks.cpp
        tests/baseline.cpp
        tests/repair.cpp
)
