#include "chunks.hpp"

namespace didpix::model {
namespace {
void BatchCuda(benchmark::State &state) {
    fixture::chunks(state, true);
}

BENCHMARK(BatchCuda)->Args({65539, 128})->Args({1048579, 4096})->UseRealTime();
} // namespace
} // namespace didpix::model
