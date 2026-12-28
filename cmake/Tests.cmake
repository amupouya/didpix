include(GoogleTest)

function(didpix_tests name)
    if(NOT TARGET GTest::gtest_main)
        find_package(GTest CONFIG QUIET)
        if(NOT TARGET GTest::gtest_main)
            include(FetchContent)
            set(BUILD_GMOCK OFF)
            set(INSTALL_GTEST OFF)
            set(gtest_force_shared_crt ON)
            FetchContent_Declare(googletest
                URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
                URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
                SYSTEM
            )
            FetchContent_MakeAvailable(googletest)
        endif()
    endif()
    set(target didpix_${name}_tests)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE didpix::${name} GTest::gtest_main)
    gtest_discover_tests(${target} TEST_PREFIX "${name}." PROPERTIES LABELS "${name}")
endfunction()
