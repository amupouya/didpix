option(DIDPIX_WITH_ORT "Enable CPU inference with ONNX Runtime" ON)
if(DIDPIX_WITH_ORT)
    find_path(DIDPIX_ORT_INCLUDE onnxruntime_cxx_api.h
        HINTS "${DIDPIX_MODEL_ROOT}/include" PATH_SUFFIXES onnxruntime/core/session REQUIRED)
    find_library(DIDPIX_ORT_LIBRARY onnxruntime HINTS "${DIDPIX_MODEL_ROOT}/lib" REQUIRED)
    add_library(didpix_ort UNKNOWN IMPORTED)
    set_target_properties(didpix_ort PROPERTIES
        IMPORTED_LOCATION "${DIDPIX_ORT_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${DIDPIX_ORT_INCLUDE}")
    target_compile_definitions(didpix_${name} PRIVATE DIDPIX_WITH_ORT)
    target_link_libraries(didpix_${name} PRIVATE didpix_ort)
endif()
