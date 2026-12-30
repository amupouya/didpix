#include "check.hpp"
#include <didpix/apps/inference/timing.hpp>

namespace didpix::apps::inference {
namespace {
void AggregateStages(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const predict::Execution execution{{}, Duration(12), Duration(45), Duration(3), false};
    bench::measure(state, n, [&] {
        Duration total{};
        for (size_t i = 0; i < n; ++i) {
            total += timing(execution).work();
        }
        return total == Duration(60 * n);
    });
}

BENCHMARK(AggregateStages)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::inference
