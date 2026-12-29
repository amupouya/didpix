# Cross-format behavior belongs to a standalone consumer. Selecting just
# one adapter must never pull in the other adapter or its dependencies.
if(TARGET didpix_fmt.coco AND TARGET didpix_fmt.yolo)
    add_executable(didpix_fmt_conversion_tests coco_yolo.cpp)
    target_link_libraries(didpix_fmt_conversion_tests PRIVATE
        didpix::fmt.coco didpix::fmt.yolo GTest::gtest_main)
    gtest_discover_tests(didpix_fmt_conversion_tests
        TEST_PREFIX "fmt.conversion." PROPERTIES LABELS "fmt.conversion")
endif()
