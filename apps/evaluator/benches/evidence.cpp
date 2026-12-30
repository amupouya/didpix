#include "check.hpp"
#include <didpix/apps/evaluator/evidence.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void FreezeDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    bench::measure(state, n, [&] {
        auto e = data.evidence();
        return e.predictions().size() == n && e.similarity(n - 1, n - 1) == 1;
    });
}

BENCHMARK(FreezeDetections)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
