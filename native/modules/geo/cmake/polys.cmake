include(FetchContent)
find_package(GEOS 3.13 CONFIG QUIET)
if(NOT TARGET GEOS::geos_c)
    block()
        set(BUILD_SHARED_LIBS ON)
        set(BUILD_TESTING OFF)
        set(BUILD_BENCHMARKS OFF)
        FetchContent_Declare(geos
            URL https://codeload.github.com/libgeos/geos/tar.gz/refs/tags/3.13.1
            URL_HASH SHA256=724788988fa32a59b3853b876b3d865595c11dfcda7883e4e6a78e44334ac8ce
            SYSTEM
        )
        FetchContent_MakeAvailable(geos)
        if(WIN32 AND DIDPIX_BUILD_TESTS)
            # Test discovery runs the executable before a package is installed.
            set_target_properties(geos geos_c PROPERTIES
                RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
        endif()
    endblock()
endif()
target_link_libraries(didpix_geo.polys PRIVATE GEOS::geos_c)
