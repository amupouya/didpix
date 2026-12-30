if(NOT DIDPIX_WITH_ORT)
    set_property(TARGET ${target} PROPERTY DIDPIX_DISABLED_BENCHES backend.cpp batch.cpp run.cpp session.cpp)
endif()
