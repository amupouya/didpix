#include "execute.hpp"

namespace didpix::model {
namespace {
void RunCuda(benchmark::State &state) {
    fixture::dispatch(state, true);
}

BENCHMARK(RunCuda)->Arg(65536)->Arg(1048576)->UseRealTime();
} // namespace
} // namespace didpix::model
