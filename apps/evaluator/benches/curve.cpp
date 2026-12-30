#include "check.hpp"
#include <didpix/apps/evaluator/curve.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void AveragePrecisionGrid(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    auto input = data.evidence();
    double levels[]{.5, .75, .9};
    bench::measure(state, n, [&] {
        auto r = curves(input, levels, {}, 0);
        return r.levels.size() == 3 && r.map.value == 1 && r.samples == n;
    });
}

BENCHMARK(AveragePrecisionGrid)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
