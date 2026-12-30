#include "execute.hpp"

namespace didpix::model {
namespace {
void RunCpu(benchmark::State &state) {
    fixture::dispatch(state, false);
}

BENCHMARK(RunCpu)->Arg(65536)->Arg(1048576)->UseRealTime();
} // namespace
} // namespace didpix::model
