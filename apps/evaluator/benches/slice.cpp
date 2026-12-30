#include "check.hpp"
#include <didpix/apps/evaluator/slice.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void SelectBoxArea(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    Detection d(data.evidence());
    bench::measure(state, n, [&] {
        auto r = slice(d, {1, 1, 7, {{4, 8}}});
        return r.samples.size() == n && r.counts == eval::Counts{n, 0, 0};
    });
}

BENCHMARK(SelectBoxArea)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
