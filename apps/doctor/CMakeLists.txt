# Doctor | Combine evidence into findings, compare baselines, propose repairs and explain split
# leakage.
didpix_declare(apps.doctor data fmt media ann scene geo mask)

didpix_library(apps.doctor
    PUBLIC
        data.sample
        media.probe media.seq fmt.layout fmt.profile
        ann.schema ann.coverage data.snapshot
        ann.shape geo.boxes
    PRIVATE media.image media.tiff geo.obb geo.polys geo.cuboids mask.measure
    HEADERS
        include/didpix/apps/doctor/shapes.hpp
        include/didpix/apps/doctor/labels.hpp
        include/didpix/apps/doctor/files.hpp
        include/didpix/apps/doctor.hpp
        include/didpix/apps/doctor/report.hpp
    SOURCES
        src/shapes.cpp
        src/labels.cpp
        src/files.cpp
        src/report.cpp
    TESTS
        tests/shapes.cpp
        tests/labels.cpp
        tests/files.cpp
        tests/report.cpp
)
