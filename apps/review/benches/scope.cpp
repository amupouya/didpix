#include "check.hpp"
#include <didpix/apps/review/scope.hpp>

namespace didpix::apps::review {
namespace {
void IndexReviewEligibility(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 1; i <= n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    bench::measure(state, n, [&] {
        Scope out({1, 7}, samples);
        return out.eligible() == n;
    });
}

BENCHMARK(IndexReviewEligibility)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::review
