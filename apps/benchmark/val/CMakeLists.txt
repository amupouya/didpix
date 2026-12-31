# The reference client is isolated from the application and its runtime adapter.
if(DIDPIX_BENCHMARK_LIVE AND TARGET didpix_ort)
    add_executable(val_benchmark paired.cpp)
    target_link_libraries(val_benchmark PRIVATE didpix::apps.benchmark didpix_ort)
    set_target_properties(val_benchmark PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/val")
endif()
