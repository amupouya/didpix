set(providers tensor.cast geo.boxes mask.measure img.prep img.warp media.image media.tiff
    apps.cleaner apps.converter)
foreach(provider IN LISTS providers)
    if(NOT TARGET didpix::${provider})
        return()
    endif()
endforeach()
add_executable(compare_native EXCLUDE_FROM_ALL main.cpp arrays.cpp images.cpp catalog.cpp)
foreach(provider IN LISTS providers)
    target_link_libraries(compare_native PRIVATE didpix::${provider})
endforeach()

# Isolate wrapper overhead from differences between the Python wheel and native build.
find_package(OpenCV 4 CONFIG REQUIRED COMPONENTS core imgproc HINTS "$ENV{VIRTUAL_ENV}/opt/opencv")
target_sources(compare_native PRIVATE opencv.cpp)
target_link_libraries(compare_native PRIVATE opencv_core opencv_imgproc)
