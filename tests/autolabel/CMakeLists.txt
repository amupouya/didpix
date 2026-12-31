# Only the host integration test may create a runtime session.
if(NOT TARGET didpix_apps.autolabel OR NOT DIDPIX_AUTOLABEL_LOCAL OR NOT DIDPIX_WITH_ORT)
    return()
endif()
add_executable(didpix_autolabel_workflow_tests run.cpp sam.cpp)
target_link_libraries(didpix_autolabel_workflow_tests PRIVATE
    didpix::apps.autolabel didpix::model.run GTest::gtest_main)
gtest_discover_tests(didpix_autolabel_workflow_tests
    TEST_PREFIX "apps.autolabel." PROPERTIES LABELS "apps.autolabel")
