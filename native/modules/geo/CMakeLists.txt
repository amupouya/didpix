add_library(didpix_geo STATIC
    src/boxes/convert.cpp
    src/boxes/scale.cpp
    src/boxes/validate.cpp
    src/boxes/measure.cpp
    src/boxes/clip.cpp
    src/boxes/relations.cpp
    src/boxes/overlap.cpp
    src/boxes/pairs.cpp
    src/points/validate.cpp
    src/points/distance.cpp
    src/points/extrema.cpp
    src/points/nearest.cpp
    src/points/permute.cpp
)
add_library(didpix::geo ALIAS didpix_geo)
target_compile_features(didpix_geo PUBLIC cxx_std_20)
target_include_directories(didpix_geo PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

if(DIDPIX_BUILD_TESTS)
    add_subdirectory(tests)
endif()
