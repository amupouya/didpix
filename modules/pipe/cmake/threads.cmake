find_package(Threads REQUIRED)
target_link_libraries(didpix_${name} PRIVATE Threads::Threads)
