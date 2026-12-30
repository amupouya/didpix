#include "check.hpp"
#include <didpix/apps/review/audit.hpp>

namespace didpix::apps::review {
namespace {
void LookupReviewedRows(benchmark::State &state) {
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
        for (unsigned i = 0; i < n; ++i) {
            if (!report.visit(i)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(LookupReviewedRows)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::review
