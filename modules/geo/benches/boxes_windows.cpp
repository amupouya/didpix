#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void TileVisibility(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes;
    for (unsigned i = 0; i < n; ++i) {
        double x = i % 512;
        boxes.push_back({x, 0, x + 32, 16});
    }
    std::vector<ClippedBox> out(n);
    bench::measure(state, n, [&] {
        clip(boxes, {0, 0, 256, 256}, out);
        return out[240].visibility == .5 && out.back().visibility == 0;
    });
}

BENCHMARK(TileVisibility)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
