# Benchmarks are leaf clients. A selective build exposes only available providers.
find_package(benchmark 1.8 CONFIG REQUIRED)
add_custom_target(benches)
file(GLOB sources CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/apps/*/benches/*.cpp"
    "${PROJECT_SOURCE_DIR}/modules/*/benches/*.cpp")
foreach(source IN LISTS sources)
    file(RELATIVE_PATH path "${PROJECT_SOURCE_DIR}" "${source}")
    string(REPLACE "/" ";" parts "${path}")
    list(GET parts 0 group)
    list(GET parts 1 domain)
    # Test ownership already encodes split families and optional backends.
    get_filename_component(file "${source}" NAME)
    set(test "${PROJECT_SOURCE_DIR}/${group}/${domain}/tests/${file}")
    if(NOT EXISTS "${test}")
        message(FATAL_ERROR "No matching test for ${path}")
    endif()
    get_property(component GLOBAL PROPERTY "DIDPIX_FILE_${test}")
    if(NOT TARGET didpix::${component})
        continue()
    endif()
    set(target "bench.${group}.${domain}")
    if(NOT TARGET ${target})
        add_executable(${target} EXCLUDE_FROM_ALL)
        target_include_directories(${target} PRIVATE common)
        target_link_libraries(${target} PRIVATE benchmark::benchmark_main)
        add_dependencies(benches ${target})
        include("${PROJECT_SOURCE_DIR}/${group}/${domain}/benches/deps.cmake" OPTIONAL)
        list(APPEND kernels "$<TARGET_FILE:${target}>")
    endif()
    get_property(disabled TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES)
    if(file IN_LIST disabled)
        continue()
    endif()
    set_source_files_properties("${source}" PROPERTIES
        COMPILE_DEFINITIONS "DIDPIX_BENCH_SOURCE=\"${path}\"")
    target_sources(${target} PRIVATE "${source}")
    target_link_libraries(${target} PRIVATE didpix::${component})
endforeach()

get_property(scenarios GLOBAL PROPERTY DIDPIX_SCENARIOS)
if(scenarios)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/scenarios-$<CONFIG>.txt"
        CONTENT "$<JOIN:${scenarios},\n>\n")
endif()
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/kernels-$<CONFIG>.txt"
    CONTENT "$<JOIN:${kernels},\n>\n")

# External comparisons use their own paired runner and are never production dependencies.
add_subdirectory(compare)
