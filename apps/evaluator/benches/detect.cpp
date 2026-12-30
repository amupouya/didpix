#include "check.hpp"
#include <didpix/apps/evaluator/detect.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void MatchDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    auto input = data.evidence();
    bench::measure(state, n, [&] {
        Detection d(input);
        return d.matches().counts == eval::Counts{n, 0, 0} && d.mean_overlap().value == 1;
    });
}

BENCHMARK(MatchDetections)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
