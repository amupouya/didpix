include(FetchContent)
FetchContent_Declare(wide_integer
    URL https://codeload.github.com/ckormanyos/wide-integer/tar.gz/5d918dd00a0b454dd9446779c0beaaef267b3740
    URL_HASH SHA256=b7d205d11d11907468880efcb332fc03fb0af763dfb8d8c876b7339b979650a7
    SOURCE_SUBDIR math/wide_integer
)
FetchContent_MakeAvailable(wide_integer)
target_include_directories(didpix_geo.pred SYSTEM PRIVATE "${wide_integer_SOURCE_DIR}")
