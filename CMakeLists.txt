cmake_minimum_required(VERSION 3.25)
project(DidPix LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
option(DIDPIX_WITH_CUDA "Build CUDA tensor storage and enable GPU model execution" OFF)
option(DIDPIX_BUILD_BENCHES "Enable independent Google Benchmark targets" OFF)
option(DIDPIX_BUILD_TESTS "Build native correctness tests" ${PROJECT_IS_TOP_LEVEL})
set(DIDPIX_COMPONENTS "" CACHE STRING "Components to build (empty selects all implemented components)")

include(cmake/Components.cmake)
if(DIDPIX_BUILD_TESTS)
    enable_testing()
    include(cmake/Tests.cmake)
endif()

add_subdirectory(modules)
add_subdirectory(apps)
didpix_build()

if(DIDPIX_BUILD_TESTS)
    add_subdirectory(tests/architecture)
    add_subdirectory(tests/fmt)
    add_subdirectory(tests/media)
    add_subdirectory(tests/inference)
endif()

if(DIDPIX_BUILD_BENCHES)
    add_subdirectory(benches)
endif()
