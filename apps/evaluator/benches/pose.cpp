#include "check.hpp"
#include <didpix/apps/evaluator/pose.hpp>

namespace didpix::apps::evaluator {
namespace {
void ScoreVisibleJoints(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref a{{1, 1}, 2};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    eval::Joint<geo::Point2> joints[]{{1, {0, 0}, geo::Point2{3, 4}}};
    std::vector<Landmarks<geo::Point2>> rows;
    for (unsigned i = 1; i <= n; ++i) {
        rows.push_back({{a, i}, joints});
    }
    bench::measure(state, n, [&] {
        auto r = pose(roster, rows, 6);
        return r.pck.value == 1 && r.mean_distance.value == 5;
    });
}

BENCHMARK(ScoreVisibleJoints)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::evaluator
