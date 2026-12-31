#include "check.hpp"
#include <didpix/apps/autolabel/scope.hpp>

namespace didpix::apps::autolabel {
namespace {
void PlanSubjects(benchmark::State &state) {
    const auto n = size_t(state.range(0));
    data::Slot slot{
        .role = 2, .state = data::Availability::available, .asset = data::Version{3, 4}};
    std::vector<data::Sample> rows;
    std::vector<data::Subject> ids;
    std::vector<Access> rights(n, {true});
    for (size_t i = 0; i < n; ++i) {
        rows.push_back({.ref = {{1, i}, 2}, .slots = {&slot, 1}});
        ids.push_back({rows.back().ref});
    }
    data::Snapshot snapshot({{1, 2}}, rows);
    data::Selection selection({1, 2}, data::Level::sample, ids);
    bench::measure(state, n, [&] {
        auto result = plan(snapshot, selection, 2, 4, rights);
        return result.size() == n && result.back().reason == Exclusion::none;
    });
}

BENCHMARK(PlanSubjects)->Arg(100000)->Arg(1000000);
} // namespace
} // namespace didpix::apps::autolabel
