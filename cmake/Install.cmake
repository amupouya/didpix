# Preserve the component DAG for installed static consumers. Only names and
# edges cross this boundary. Host-specific SDK paths stay in the build tree.
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(_dp_dir "${CMAKE_INSTALL_LIBDIR}/cmake/DidPix")
set(_dp_components "")
set(_dp_graph "")
get_property(_dp_owners GLOBAL PROPERTY DIDPIX_OWNERS)
foreach(component IN LISTS _dp_owners)
    set(target didpix_${component})
    if(NOT TARGET ${target})
        continue()
    endif()
    list(APPEND _dp_components "${component}")
    set_target_properties(${target} PROPERTIES EXPORT_NAME "${component}")
    install(TARGETS ${target} EXPORT DidPixTargets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        FILE_SET HEADERS DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

    get_property(edges TARGET ${target} PROPERTY LINK_LIBRARIES)
    list(TRANSFORM edges REPLACE "^didpix::" "")
    string(APPEND _dp_graph "set(_dp_edges_${component} \"${edges}\")\n")
    # Media and format backends are imported, private interface targets.
    # Record their link requirements without exporting compiler-only headers.
    foreach(edge IN LISTS edges)
        if(NOT edge MATCHES "^didpix_(parsers|codecs)_")
            continue()
        endif()
        get_property(libs TARGET ${edge} PROPERTY INTERFACE_LINK_LIBRARIES)
        set(requirements "")
        foreach(lib IN LISTS libs)
            if(IS_ABSOLUTE "${lib}")
                get_filename_component(file "${lib}" NAME)
                string(REGEX REPLACE "^lib|[.](so|a|dylib|lib)$" "" file "${file}")
                list(APPEND requirements "library:${file}")
            else()
                list(APPEND requirements "${lib}")
            endif()
        endforeach()
        string(APPEND _dp_graph "set(_dp_links_${edge} \"${requirements}\")\n")
    endforeach()
endforeach()

install(EXPORT DidPixTargets NAMESPACE didpix:: DESTINATION "${_dp_dir}")
configure_package_config_file("${CMAKE_CURRENT_LIST_DIR}/DidPixConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/DidPixConfig.cmake" INSTALL_DESTINATION "${_dp_dir}")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/DidPixConfig.cmake" DESTINATION "${_dp_dir}")
install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/DidPix")
