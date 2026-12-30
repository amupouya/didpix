# Optional reference client. Production mask targets stay independent of OpenCV.
if(TARGET opencv_imgproc AND TARGET didpix::mask.measure)
    find_package(ZLIB QUIET)
    if(ZLIB_FOUND)
        add_executable(bench.mask.coco EXCLUDE_FROM_ALL
            "${PROJECT_SOURCE_DIR}/modules/mask/benches/coco/main.cpp")
        target_link_libraries(bench.mask.coco PRIVATE didpix::mask.measure
            opencv_core opencv_imgproc ZLIB::ZLIB)
    endif()
endif()
