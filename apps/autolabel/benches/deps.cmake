if(NOT DIDPIX_AUTOLABEL_LOCAL)
    set_property(TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES local.cpp tiles.cpp)
elseif(DIDPIX_WITH_ORT)
    add_executable(bench.autolabel.volume EXCLUDE_FROM_ALL
        "${PROJECT_SOURCE_DIR}/apps/autolabel/benches/volume/main.cpp")
    target_link_libraries(bench.autolabel.volume PRIVATE didpix::apps.autolabel didpix::model.run)
endif()
