#include "check.hpp"
#include <didpix/apps/evaluator/depth.hpp>

namespace didpix::apps::evaluator {
namespace {
void ScoreDepthPixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref a{{1, 1}, 2};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    std::vector<scene::Reading> prediction(n * n, {3, true, 3, {}}), truth(n * n, {2, true, 2, {}});
    DepthPair pairs[]{{a, {4, 2}, n, n, prediction, truth}};
    bench::measure(state, n * n, [&] {
        auto r = depth(roster, pairs);
        return r.coverage.value == 1 && r.mae_m.value == 1;
    });
}

BENCHMARK(ScoreDepthPixels)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::evaluator
