# Typed stage order, sampled parameters, combined transforms, replay, source maps and bounded
# traces. Each mathematical or pixel operation stays with its provider.
didpix_declare(pipe buf tensor geo mask raster img scene ann)

didpix_declare(pipe.graph)
didpix_library(pipe.graph
    HEADERS include/didpix/pipe/graph.hpp
    SOURCES src/graph.cpp
    TESTS tests/graph.cpp
)

didpix_declare(pipe.sample)
didpix_library(pipe.sample
    HEADERS include/didpix/pipe/sample.hpp
    SOURCES src/sample.cpp
    TESTS tests/sample.cpp
)

didpix_declare(pipe.map geo.coords geo.maps geo.frames geo.boxes)
didpix_library(pipe.map
    PUBLIC geo.coords geo.maps geo.frames geo.boxes
    HEADERS include/didpix/pipe/map.hpp
    SOURCES src/map.cpp
    TESTS tests/map.cpp
)

didpix_declare(pipe.image
    pipe.map img.view img.warp img.color img.tone img.filter img.edge img.morph img.hist img.blend
    img.prep tensor.layout tensor.view tensor.cast tensor.quant mask.runs geo.maps geo.boxes
)
didpix_library(pipe.image
    PUBLIC
        pipe.map img.view img.warp img.tone img.morph img.hist img.blend img.prep tensor.layout
        tensor.view tensor.cast tensor.quant mask.runs geo.maps geo.boxes
    PRIVATE img.color img.filter img.edge
    HEADERS include/didpix/pipe/image.hpp
    SOURCES src/image.cpp src/image_effect.cpp src/image_tensor.cpp
    TESTS tests/image.cpp tests/image_tensor.cpp
)

didpix_declare(pipe.spatial
    buf pipe.map scene.clock scene.sensor scene.attr scene.sync scene.calib scene.cloud
    scene.depth scene.mesh scene.volume geo.frames geo.coords geo.grid geo.mesh geo.cuboids
    geo.warp geo.maps geo.camera mask.dense tensor.view tensor.layout
)
didpix_library(pipe.spatial
    PUBLIC
        pipe.map scene.clock scene.sensor scene.attr scene.sync scene.calib scene.cloud
        scene.depth scene.mesh scene.volume geo.frames geo.coords geo.grid geo.cuboids geo.maps
    PRIVATE buf tensor.view tensor.layout geo.warp geo.mesh geo.camera mask.dense
    HEADERS include/didpix/pipe/spatial.hpp
    SOURCES src/spatial.cpp src/spatial_cloud.cpp src/spatial_sensor.cpp
    TESTS tests/spatial.cpp tests/spatial_sensor.cpp
)

didpix_declare(pipe.labels
    pipe.map ann.shape ann.object ann.schema ann.policy ann.track geo.boxes geo.coords geo.obb
    geo.maps geo.polys geo.warp geo.paths geo.frames geo.cuboids mask.dense mask.runs mask.measure
    mask.regions raster.fill raster.contours
)
didpix_library(pipe.labels
    PUBLIC
        pipe.map ann.shape ann.object ann.schema ann.policy ann.track geo.boxes geo.coords geo.obb
        geo.maps geo.polys geo.paths geo.frames geo.cuboids mask.dense mask.runs
    PRIVATE geo.warp mask.measure mask.regions raster.fill raster.contours
    HEADERS include/didpix/pipe/labels.hpp
    SOURCES src/labels.cpp src/labels.hpp src/labels_mask.cpp src/labels_spatial.cpp
    TESTS tests/labels.cpp tests/labels_spatial.cpp
)

didpix_declare(pipe.plan pipe.graph)
didpix_library(pipe.plan
    PUBLIC pipe.graph
    HEADERS include/didpix/pipe/plan.hpp
    SOURCES src/plan.cpp
    TESTS tests/plan.cpp
)

didpix_declare(pipe.trace pipe.graph pipe.map)
didpix_library(pipe.trace
    PUBLIC pipe.graph pipe.map
    HEADERS include/didpix/pipe/trace.hpp
    SOURCES src/trace.cpp
    TESTS tests/trace.cpp
)

didpix_declare(pipe.replay pipe.graph pipe.sample)
didpix_library(pipe.replay
    PUBLIC pipe.graph pipe.sample
    HEADERS include/didpix/pipe/replay.hpp
    SOURCES src/replay.cpp
    TESTS tests/replay.cpp
)

didpix_declare(pipe.run
    pipe.graph pipe.sample pipe.map pipe.image pipe.spatial pipe.labels pipe.plan pipe.trace
    pipe.replay img.view img.warp tensor.layout tensor.view geo.coords geo.cuboids ann.policy
)
didpix_library(pipe.run
    PUBLIC
        pipe.graph pipe.sample pipe.map pipe.image pipe.spatial pipe.labels pipe.plan pipe.trace
        pipe.replay img.view img.warp tensor.layout ann.policy
    PRIVATE tensor.view geo.coords geo.cuboids
    HEADERS include/didpix/pipe/run.hpp
    SOURCES src/run.cpp src/run_image.cpp src/run_spatial.cpp
    TESTS tests/run.cpp tests/run_image.cpp
)

didpix_declare(pipe.batch pipe.run)
didpix_library(pipe.batch
    BACKEND cmake/threads.cmake
    PUBLIC pipe.run
    HEADERS include/didpix/pipe/batch.hpp
    SOURCES src/batch.cpp
    TESTS tests/batch.cpp
)
