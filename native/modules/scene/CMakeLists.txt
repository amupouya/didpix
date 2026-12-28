# Sensor records, clocks, synchronization, calibration history, point attributes, depth, mesh
# and volume payloads, sampling and source correspondence. No review policy.
didpix_declare(scene buf tensor geo mask)

didpix_declare(scene.clock buf)
didpix_library(scene.clock
    PRIVATE buf
    HEADERS include/didpix/scene/clock.hpp
    SOURCES src/clock.cpp
    TESTS tests/clock.cpp
)
