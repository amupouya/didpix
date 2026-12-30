if(NOT DIDPIX_WITH_ORT)
    set_property(TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES trial.cpp)
endif()
