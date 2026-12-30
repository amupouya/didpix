if(NOT DIDPIX_WITH_ORT)
    set_property(TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES run.cpp local.cpp)
endif()
