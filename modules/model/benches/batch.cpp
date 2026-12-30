#include "chunks.hpp"

namespace didpix::model {
namespace {
void BatchCpu(benchmark::State &state) {
    fixture::chunks(state, false);
}

BENCHMARK(BatchCpu)->Args({262147, 8})->Args({1048579, 4096})->UseRealTime();
} // namespace
} // namespace didpix::model
