#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void ScoreProposals(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    std::vector<BoxOverlap> out(n);
    bench::measure(state, n, [&] {
        overlap(XYXY{0, 0, 4, 4}, boxes, out);
        return out.back().iou == 0.5;
    });
}

BENCHMARK(ScoreProposals)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
