#include "check.hpp"
#include <didpix/predict/tiles.hpp>

namespace didpix::predict {
namespace {
void PlanWindows(benchmark::State &state) {
    const auto n = static_cast<int>(state.range(0));
    const Windows plan(n * 128 + 128, n * 128 + 128, {256, 256, 128, 128, 1u << 20});
    bench::measure(state, plan.size(), [&] {
        uint64_t sum = 0;
        for (size_t i = 0; i < plan.size(); ++i) {
            const auto crop = plan[i];
            sum += crop.x + crop.y;
        }
        return sum == plan.size() * (n - 1) * 128;
    });
}

BENCHMARK(PlanWindows)->Arg(64)->Arg(1024);
} // namespace
} // namespace didpix::predict
