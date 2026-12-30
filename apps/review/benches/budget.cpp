#include "check.hpp"
#include <didpix/apps/review/budget.hpp>

namespace didpix::apps::review {
namespace {
void EstimateFromHistory(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint64_t> history(n, 30000);
    bench::measure(state, n, [&] { return estimate(3600000, history).count == 120; });
}

BENCHMARK(EstimateFromHistory)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::review
