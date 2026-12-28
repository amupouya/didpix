cmake_minimum_required(VERSION 3.25)
project(DidPix LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

option(DIDPIX_BUILD_TESTS "Build standalone DidPix tests" ${PROJECT_IS_TOP_LEVEL})
if(DIDPIX_BUILD_TESTS)
    enable_testing()
    include(cmake/DidPixTests.cmake)
endif()

add_subdirectory(modules/geo)

add_library(didpix INTERFACE)
add_library(didpix::didpix ALIAS didpix)
target_link_libraries(didpix INTERFACE didpix::geo)
