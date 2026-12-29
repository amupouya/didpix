# Doctor | Combine evidence into findings, compare baselines, propose repairs and explain split
# leakage.
didpix_declare(apps.doctor data fmt media ann scene geo mask)

didpix_library(apps.doctor
    PUBLIC
        data.sample
    HEADERS
        include/didpix/apps/doctor.hpp
        include/didpix/apps/doctor/report.hpp
    SOURCES
        src/report.cpp
    TESTS
        tests/report.cpp
)
