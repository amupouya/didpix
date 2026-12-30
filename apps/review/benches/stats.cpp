#include "check.hpp"
#include <didpix/apps/review/stats.hpp>

namespace didpix::apps::review {
namespace {
void SummarizeVisits(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 1; i <= n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    auto q = choose(scope, {8, 12, {n, 0}});
    std::vector<Visit> visits;
    for (auto &item : q.items) {
        visits.push_back({item.sample.ref, 10, {}});
    }
    Audit report(std::move(q), std::move(visits));
    bench::measure(state, n, [&] {
        auto r = summary(report);
        return r.pending == 0 && r.work.visits == n;
    });
}

BENCHMARK(SummarizeVisits)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::review
