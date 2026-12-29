# Check the actual declarations too. An unused domain has no link target to inspect.
get_property(core_owners GLOBAL PROPERTY DIDPIX_OWNERS)
foreach(owner IN LISTS core_owners)
    if(owner MATCHES "^store($|[.])")
        message(FATAL_ERROR "Project persistence belongs to the host application: ${owner}")
    endif()
endforeach()

# Exercise the real component helpers on a tiny out-of-tree consumer. A negative
# case passes only for its intended diagnostic, never for a compiler failure.
foreach(case valid app_scope app_parent app_nested eval_model eval_predict predict_eval cuda_backend model_pipe model_reverse model_signature model_backend
             pipe_storage pipe_graph pipe_reverse cycle forbidden private transitive leak unavailable late reverse tools
             backend backend_link mask_reverse mask_geo raster_reverse tensor_reverse img_reverse io_reverse scene_reverse img_backend img_link media_reverse media_backend media_link
             fmt_decoder fmt_sibling fmt_backend fmt_link
             data_reverse data_sibling data_storage data_formats data_decoder data_private data_sample_reverse data_include data_late data_provider
             ann_reverse ann_attr_reverse ann_attr_include sibling sibling_api sibling_duplicate
             sibling_alias sibling_dot leak_alias)
    add_test(NAME architecture.${case}
        COMMAND "${CMAKE_COMMAND}"
            "-DCASE=${case}" "-DNATIVE=${PROJECT_SOURCE_DIR}"
            "-DWORK=${CMAKE_CURRENT_BINARY_DIR}/${case}"
            "-DGENERATOR=${CMAKE_GENERATOR}" "-DCXX=${CMAKE_CXX_COMPILER}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/check.cmake")
    set_tests_properties(architecture.${case} PROPERTIES LABELS architecture)
endforeach()
