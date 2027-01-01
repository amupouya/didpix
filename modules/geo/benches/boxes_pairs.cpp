#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void GatherOverlaps(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    std::vector<BoxPair> pairs;
    for (unsigned i = 0; i < n; ++i) {
        pairs.push_back({i, n - 1 - i});
    }
    std::vector<BoxOverlap> out(n);
    bench::measure(state, n, [&] {
        overlap_pairs(boxes, boxes, pairs, out);
        return out.back().iou == 1;
    });
}

void CartesianBoxes(benchmark::State &state) {
    const size_t n = state.range(0);
    std::vector<XYXY> boxes;
    for (size_t i = 0; i < n; ++i) {
        const double x = i % 96;
        boxes.push_back({x, 0, x + 8, 4});
    }
    std::vector<BoxOverlap> out(n * n);
    bench::measure(state, n * n, [&] {
        overlap_block(boxes, boxes, out);
        return out.front().iou == 1 && out.back().iou == 1 && out[1].intersection_area == 28;
    });
}

BENCHMARK(CartesianBoxes)->Arg(32)->Arg(512)->Arg(1024);

BENCHMARK(GatherOverlaps)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
