if(NOT TARGET didpix_media.mesh OR NOT TARGET didpix_media.array)
    return()
endif()

# Load Assimp first to exercise shared libraries with overlapping ZIP names.
add_executable(didpix_media_codecs_tests codecs.cpp)
target_link_libraries(didpix_media_codecs_tests PRIVATE
    didpix::media.mesh didpix::media.array GTest::gtest_main)
gtest_discover_tests(didpix_media_codecs_tests
    TEST_PREFIX "media." PROPERTIES LABELS "media.codecs")
