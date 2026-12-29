# The runtime API needs C++ headers and cudart only. No device compilation.
set(DIDPIX_NVIDIA_ROOT "" CACHE PATH "Optional NVIDIA wheel directory containing cuda_runtime")
if(DIDPIX_NVIDIA_ROOT)
    find_library(DIDPIX_CUDART NAMES cudart libcudart.so.12
        PATHS "${DIDPIX_NVIDIA_ROOT}/cuda_runtime/lib" NO_DEFAULT_PATH REQUIRED)
    add_library(CUDA::cudart UNKNOWN IMPORTED)
    set_target_properties(CUDA::cudart PROPERTIES
        IMPORTED_LOCATION "${DIDPIX_CUDART}"
        INTERFACE_INCLUDE_DIRECTORIES
            "${DIDPIX_NVIDIA_ROOT}/cuda_runtime/include;${DIDPIX_NVIDIA_ROOT}/cuda_nvcc/include")
else()
    find_package(CUDAToolkit REQUIRED)
endif()
target_link_libraries(didpix_${name} PRIVATE CUDA::cudart)
