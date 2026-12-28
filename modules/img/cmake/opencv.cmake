# Only image kernels need the C++ development package. A minimal OpenCV
# build uses BUILD_LIST=core,imgproc. Set OpenCV_DIR for a custom prefix.
if(NOT TARGET opencv_imgproc OR NOT TARGET opencv_core)
    find_package(OpenCV 4 CONFIG REQUIRED COMPONENTS core imgproc
        HINTS "$ENV{VIRTUAL_ENV}/opt/opencv")
endif()
didpix_check_includes("${name}" "${root}" src/cv.hpp)
target_link_libraries(didpix_${name} PRIVATE opencv_core opencv_imgproc)
