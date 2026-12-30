#include "check.hpp"
#include <didpix/apps/splitter/random.hpp>

namespace didpix::apps::splitter {
namespace {
void ShuffleAssignmentOrder(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        auto order = permutation(n, 42);
        benchmark::DoNotOptimize(order.data());
        return order.size() == n && order[0] < n && order[0] != order[1];
    });
}

BENCHMARK(ShuffleAssignmentOrder)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::splitter
