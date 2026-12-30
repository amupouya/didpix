#include "check.hpp"
#include <didpix/apps/evaluator/threshold.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void FitValidationThreshold(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    Detection d(data.evidence(eval::Split::validation));
    bench::measure(state, n, [&] {
        Thresholds p(d, {1, 2});
        return p.decisions().at(7).cutoff == .8;
    });
}

BENCHMARK(FitValidationThreshold)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
