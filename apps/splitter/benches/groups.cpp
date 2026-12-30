#include "check.hpp"
#include <didpix/apps/splitter/groups.hpp>

namespace didpix::apps::splitter {
namespace {
void GroupSimilarityEvidence(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Membership> evidence;
    for (unsigned i = 0; i < n; ++i) {
        evidence.push_back(
            {{data::Relation::duplicate, 1, i / 2}, {{1, i}, 1}, i + 1, true, i % 2 ? .8 : 1.});
    }
    bench::measure(state, n, [&] {
        auto r = groups(evidence, {}, .9);
        return r.below == n / 2;
    });
}

BENCHMARK(GroupSimilarityEvidence)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::splitter
