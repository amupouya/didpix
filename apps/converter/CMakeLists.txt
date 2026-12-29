# Converter | Plan source-to-target mapping, show losses, require explicit substitutions,
# export and verify.
didpix_declare(apps.converter data fmt media ann scene raster geo mask)

didpix_library(apps.converter
    PUBLIC
        fmt.profile fmt.coco fmt.yolo
        fmt.ids fmt.loss data.sample ann.schema ann.object
    PRIVATE
        fmt.voc fmt.cvat fmt.oid fmt.labelme fmt.openlabel fmt.kitti fmt.nus
    HEADERS
        include/didpix/apps/converter/source.hpp
        include/didpix/apps/converter/mapping.hpp
        include/didpix/apps/converter.hpp
        include/didpix/apps/converter/profile.hpp
    SOURCES
        src/source.cpp
        src/mapping.cpp
        src/profile.cpp
    TESTS
        tests/source.cpp
        tests/mapping.cpp
        tests/profile.cpp
)
