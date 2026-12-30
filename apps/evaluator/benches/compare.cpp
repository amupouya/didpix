#include "check.hpp"
#include <didpix/apps/evaluator/compare.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void AttributeMisses(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    Detection a(data.evidence());
    data.predictions.rows.clear();
    data.predictions.version = {2, 2};
    Detection b(a.evidence().repredict(data.predictions));
    bench::measure(state, n, [&] {
        auto r = compare(a, b);
        return r.axis == eval::Change::model && r.differences.size() == n &&
               r.new_rates.recall.value == 0;
    });
}

BENCHMARK(AttributeMisses)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
