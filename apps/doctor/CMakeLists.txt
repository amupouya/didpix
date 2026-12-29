# Doctor | Combine evidence into findings, compare baselines, propose repairs and explain split
# leakage.
didpix_declare(apps.doctor data fmt media ann scene geo mask)

didpix_library(apps.doctor
    PUBLIC
        data.sample
        media.probe media.seq fmt.layout fmt.profile
        ann.schema ann.coverage data.snapshot
    PRIVATE media.image media.tiff
    HEADERS
        include/didpix/apps/doctor/labels.hpp
        include/didpix/apps/doctor/files.hpp
        include/didpix/apps/doctor.hpp
        include/didpix/apps/doctor/report.hpp
    SOURCES
        src/labels.cpp
        src/files.cpp
        src/report.cpp
    TESTS
        tests/labels.cpp
        tests/files.cpp
        tests/report.cpp
)
