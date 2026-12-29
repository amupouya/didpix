# Converter | Plan source-to-target mapping, show losses, require explicit substitutions,
# export and verify.
didpix_declare(apps.converter data fmt media ann scene raster geo mask)

didpix_library(apps.converter
    PUBLIC
        fmt.profile fmt.coco fmt.yolo
    PRIVATE
        fmt.voc fmt.cvat fmt.oid fmt.labelme fmt.openlabel fmt.kitti fmt.nus
    HEADERS
        include/didpix/apps/converter.hpp
        include/didpix/apps/converter/profile.hpp
    SOURCES
        src/profile.cpp
    TESTS
        tests/profile.cpp
)
