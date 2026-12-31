# Only the private report codec needs JSON. A consumer may supply an SDK include root.
find_path(DIDPIX_BENCHMARK_JSON_INCLUDE nlohmann/json.hpp
    HINTS "$ENV{VIRTUAL_ENV}/opt/benchmark-json/nlohmann_json/include"
          "${PROJECT_SOURCE_DIR}/../.venv/opt/benchmark-json/nlohmann_json/include"
    REQUIRED)
target_include_directories(didpix_${name} SYSTEM PRIVATE "${DIDPIX_BENCHMARK_JSON_INCLUDE}")
if(DIDPIX_WITH_CUDA AND DIDPIX_BENCHMARK_LIVE)
    target_compile_definitions(didpix_${name} PRIVATE DIDPIX_BENCHMARK_CUDA)
endif()

# std::jthread may require an explicit thread library on the consumer platform.
find_package(Threads REQUIRED)
target_link_libraries(didpix_${name} PRIVATE Threads::Threads)
