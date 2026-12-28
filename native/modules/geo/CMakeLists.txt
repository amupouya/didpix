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
    src/paths/predicates.cpp
    src/paths/project.cpp
    src/paths/intersect.cpp
    src/paths/distance.cpp
    src/paths/length.cpp
    src/paths/nearest.cpp
    src/paths/clip.cpp
    src/paths/simplify.cpp
)
add_library(didpix::geo ALIAS didpix_geo)
target_compile_features(didpix_geo PUBLIC cxx_std_20)
target_include_directories(didpix_geo PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

if(DIDPIX_BUILD_TESTS)
    add_subdirectory(tests)
endif()

# Fixed-size integer fallback for ambiguous orientation tests. The header
# remains private and the dependency's examples and tests are never configured.
include(FetchContent)
FetchContent_Declare(wide_integer
    URL https://codeload.github.com/ckormanyos/wide-integer/tar.gz/5d918dd00a0b454dd9446779c0beaaef267b3740
    URL_HASH SHA256=b7d205d11d11907468880efcb332fc03fb0af763dfb8d8c876b7339b979650a7
    SOURCE_SUBDIR math/wide_integer
)
FetchContent_MakeAvailable(wide_integer)
target_include_directories(didpix_geo SYSTEM PRIVATE "${wide_integer_SOURCE_DIR}")
