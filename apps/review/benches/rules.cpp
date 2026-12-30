#include "check.hpp"
#include <didpix/apps/review/rules.hpp>

namespace didpix::apps::review {
namespace {
void InferClassCorrections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 1; i <= n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    auto q = choose(scope, {8, 12, {n, 0}});
    std::vector<Visit> visits;
    for (auto &item : q.items) {
        auto ref = item.sample.ref;
        auto id = ref.key.id;
        Finding finding{
            id, {1, 7}, ref, {4, 2}, {6, 3}, Issue::category, Box{{6, 3}, 5, {0, 0, 2, 2}}};
        ann::ReviewEvent event{
            {6, 3}, 1,  2, ann::Role::reviewer, 3, ann::Verdict::correct, "wrong class", "",
            {},     id, {}};
        Correction result{{1, 8}, {ref.key, 2}, {4, 3}, Box{{6, 4}, 9, {0, 0, 2, 2}}};
        visits.push_back({ref, 10, {Decision(finding, event, result)}});
    }
    Audit report(std::move(q), std::move(visits));
    bench::measure(state, n, [&] {
        auto r = suggest(scope, report);
        return r.size() == 1 && r.front().corrections == n && r.front().to == 9;
    });
}

BENCHMARK(InferClassCorrections)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::review
