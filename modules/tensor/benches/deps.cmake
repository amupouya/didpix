# Run separately so both implementations can share the same two frame buffers.
if(TARGET didpix::tensor.copy)
    add_executable(bench.tensor.pitch EXCLUDE_FROM_ALL
        "${PROJECT_SOURCE_DIR}/modules/tensor/benches/pitch/main.cpp")
    target_link_libraries(bench.tensor.pitch PRIVATE didpix::tensor.copy)
endif()

if(TARGET didpix::tensor.compare AND TARGET didpix::tensor.quant)
    add_executable(bench.tensor.bulk EXCLUDE_FROM_ALL
        "${PROJECT_SOURCE_DIR}/modules/tensor/benches/bulk/main.cpp")
    target_link_libraries(bench.tensor.bulk PRIVATE didpix::tensor.copy
        didpix::tensor.compare didpix::tensor.quant)
endif()
