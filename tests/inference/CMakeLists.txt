# Host integration tests may create sessions. The app itself stays behind predict.
if(NOT TARGET didpix_apps.inference OR NOT DIDPIX_WITH_ORT)
    return()
endif()

add_executable(didpix_inference_workflow_tests run.cpp)
target_link_libraries(didpix_inference_workflow_tests PRIVATE
    didpix::apps.inference didpix::model.run GTest::gtest_main)
gtest_discover_tests(didpix_inference_workflow_tests
    TEST_PREFIX "apps.inference." PROPERTIES LABELS "apps.inference")

# Never open a device or network connection during discovery or routine CTest runs.
add_executable(didpix_inference_live_check EXCLUDE_FROM_ALL live.cpp)
target_link_libraries(didpix_inference_live_check PRIVATE didpix::apps.inference didpix::model.run)

if(DIDPIX_WITH_CUDA)
    target_compile_definitions(didpix_inference_workflow_tests PRIVATE DIDPIX_TEST_CUDA)
    target_compile_definitions(didpix_inference_live_check PRIVATE DIDPIX_TEST_CUDA)
endif()
