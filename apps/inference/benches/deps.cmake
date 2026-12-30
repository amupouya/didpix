# Explicit opt-in. The diagnostic graph is generated outside the build.
if(DIDPIX_WITH_ORT)
    add_executable(bench.inference.volume EXCLUDE_FROM_ALL
        "${PROJECT_SOURCE_DIR}/apps/inference/benches/volume/main.cpp")
    target_link_libraries(bench.inference.volume PRIVATE didpix::apps.inference)
else()
    set_property(TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES tiles.cpp)
endif()
