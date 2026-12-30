#include "check.hpp"
#include <didpix/apps/evaluator/segment.hpp>

namespace didpix::apps::evaluator {
namespace {
void ScoreVoxelMasks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref a{{1, 1}, 2};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    std::vector<mask::Run> runs;
    for (unsigned i = 0; i < n; ++i) {
        runs.push_back({2, i, 0, 512});
    }
    mask::Runs full({512, n, 3}, runs);
    MaskPair rows[]{{a, full, full}};
    bench::measure(state, n, [&] {
        auto r = segment(roster, rows);
        return r.mean_iou.value == 1;
    });
}

BENCHMARK(ScoreVoxelMasks)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::evaluator
