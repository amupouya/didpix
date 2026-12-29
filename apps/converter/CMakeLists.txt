# Converter | Plan source-to-target mapping, show losses, require explicit substitutions,
# export and verify.
didpix_declare(apps.converter data fmt media ann scene raster geo mask)

didpix_library(apps.converter
    PUBLIC
        fmt.profile fmt.coco fmt.yolo
        fmt.ids fmt.loss data.sample ann.schema ann.object
        geo.boxes fmt.layout fmt.rle
        fmt.yolo_txt
    PRIVATE
        mask.measure geo.polys
        fmt.voc fmt.cvat fmt.oid fmt.labelme fmt.openlabel fmt.kitti fmt.nus
    HEADERS
        include/didpix/apps/converter/batch.hpp
        include/didpix/apps/converter/verify.hpp
        include/didpix/apps/converter/stage.hpp
        include/didpix/apps/converter/plan.hpp
        include/didpix/apps/converter/detect.hpp
        include/didpix/apps/converter/source.hpp
        include/didpix/apps/converter/mapping.hpp
        include/didpix/apps/converter.hpp
        include/didpix/apps/converter/profile.hpp
    SOURCES
        src/batch.cpp
        src/verify.cpp
        src/stage.cpp
        src/plan.cpp
        src/detect.cpp
        tests/fixture.hpp
        src/source.cpp
        src/mapping.cpp
        src/profile.cpp
    TESTS
        tests/batch.cpp
        tests/verify.cpp
        tests/stage.cpp
        tests/plan.cpp
        tests/detect.cpp
        tests/source.cpp
        tests/mapping.cpp
        tests/profile.cpp
)
