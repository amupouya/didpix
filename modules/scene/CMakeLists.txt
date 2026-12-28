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

didpix_declare(scene.sensor scene.clock geo.frames)
didpix_library(scene.sensor
    PUBLIC scene.clock geo.frames
    HEADERS include/didpix/scene/sensor.hpp
    SOURCES src/sensor.cpp
    TESTS tests/sensor.cpp
)

didpix_declare(scene.sync scene.sensor buf)
didpix_library(scene.sync
    PUBLIC scene.sensor
    PRIVATE buf
    HEADERS include/didpix/scene/sync.hpp
    SOURCES src/sync.cpp
    TESTS tests/sync.cpp
)

didpix_declare(scene.calib scene.sensor geo.camera buf)
didpix_library(scene.calib
    PUBLIC scene.sensor geo.camera
    PRIVATE buf
    HEADERS include/didpix/scene/calib.hpp
    SOURCES src/calib.cpp
    TESTS tests/calib.cpp
)

didpix_declare(scene.attr scene.sensor tensor.view buf tensor.cast)
didpix_library(scene.attr
    PUBLIC scene.sensor tensor.view
    PRIVATE buf tensor.cast
    HEADERS include/didpix/scene/attr.hpp
    SOURCES src/attr.cpp
    TESTS tests/attr.cpp
)

didpix_declare(scene.cloud scene.attr geo.grid mask.components buf tensor.view)
didpix_library(scene.cloud
    PUBLIC scene.attr geo.grid mask.components
    PRIVATE buf tensor.view
    HEADERS include/didpix/scene/cloud.hpp
    SOURCES src/cloud.cpp
    TESTS tests/cloud.cpp
)

didpix_declare(scene.depth scene.calib mask.dense tensor.view buf tensor.cast)
didpix_library(scene.depth
    PUBLIC scene.calib mask.dense tensor.view buf
    PRIVATE tensor.cast
    HEADERS include/didpix/scene/depth.hpp
    SOURCES src/depth.cpp
    TESTS tests/depth.cpp
)

didpix_declare(scene.mesh scene.attr geo.mesh buf tensor.view)
didpix_library(scene.mesh
    PUBLIC scene.attr geo.mesh
    PRIVATE buf tensor.view
    HEADERS include/didpix/scene/mesh.hpp
    SOURCES src/mesh.cpp
    TESTS tests/mesh.cpp
)

didpix_declare(scene.volume scene.sensor geo.grid mask.runs tensor.view mask.ops tensor.slice tensor.cast buf)
didpix_library(scene.volume
    PUBLIC scene.sensor geo.grid mask.runs tensor.view
    PRIVATE mask.ops tensor.slice tensor.cast buf
    HEADERS include/didpix/scene/volume.hpp
    SOURCES src/volume.cpp
    TESTS tests/volume.cpp
)
