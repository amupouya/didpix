# Converter | Plan source-to-target mapping, show losses, require explicit substitutions,
# export and verify.
didpix_declare(apps.converter data fmt media ann scene raster geo mask io)

didpix_library(apps.converter
    PUBLIC
        data.sample ann.schema ann.object geo.boxes
        fmt.profile fmt.sidecar fmt.ids fmt.layout fmt.loss fmt.rle fmt.coco fmt.yolo fmt.yolo_txt
    PRIVATE
        mask.measure geo.polys io.atomic io.file io.reader io.stream
        fmt.voc fmt.cvat fmt.oid fmt.labelme fmt.openlabel fmt.kitti fmt.nus
    HEADERS
        include/didpix/apps/converter.hpp
        include/didpix/apps/converter/profile.hpp
        include/didpix/apps/converter/mapping.hpp
        include/didpix/apps/converter/source.hpp
        include/didpix/apps/converter/detect.hpp
        include/didpix/apps/converter/plan.hpp
        include/didpix/apps/converter/stage.hpp
        include/didpix/apps/converter/verify.hpp
        include/didpix/apps/converter/batch.hpp
        include/didpix/apps/converter/local.hpp
    SOURCES
        src/profile.cpp
        src/mapping.cpp
        src/source.cpp
        src/detect.cpp
        src/plan.cpp
        src/stage.cpp
        src/verify.cpp
        src/batch.cpp
        src/readback.hpp
        src/local.cpp
        # Private header ownership is required for local test includes.
        tests/fixture.hpp
    TESTS
        tests/profile.cpp
        tests/mapping.cpp
        tests/source.cpp
        tests/detect.cpp
        tests/plan.cpp
        tests/stage.cpp
        tests/verify.cpp
        tests/batch.cpp
        tests/local.cpp
)
