# The offline report reader has no model runtime or device dependency.
didpix_declare(apps.benchmark media model predict pipe tensor)
option(DIDPIX_BENCHMARK_LIVE "Include prepared model and prediction workflows" ON)

set(families spec workload plan trace memory stats check run compare report)
set(providers tensor.compare)
set(headers include/didpix/apps/benchmark/saved.hpp)
if(DIDPIX_BENCHMARK_LIVE)
    list(APPEND families model pipeline)
    list(APPEND providers model.run predict.run)
    list(APPEND headers include/didpix/apps/benchmark.hpp)
    if(DIDPIX_WITH_CUDA)
        list(APPEND providers model.cuda)
    endif()
endif()

set(sources)
if(DIDPIX_BENCHMARK_LIVE AND DIDPIX_WITH_CUDA)
    list(APPEND sources src/model_cuda.cpp)
endif()
set(tests)
if(DIDPIX_BENCHMARK_LIVE AND DIDPIX_WITH_CUDA)
    list(APPEND tests tests/model_cuda.cpp)
endif()
foreach(family IN LISTS families)
    list(APPEND headers include/didpix/apps/benchmark/${family}.hpp)
    list(APPEND sources src/${family}.cpp)
    list(APPEND tests tests/${family}.cpp)
endforeach()
didpix_library(apps.benchmark
    PUBLIC ${providers}
    HEADERS ${headers}
    SOURCES ${sources} tests/fixture.hpp
    TESTS ${tests}
    BACKEND cmake/backend.cmake
)
