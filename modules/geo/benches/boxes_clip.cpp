#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void ClipDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    std::vector<ClippedBox> out(n);
    bench::measure(state, n, [&] {
        clip(boxes, {0, 0, 4, 4}, out);
        return out.back().visibility == 0.5;
    });
}

BENCHMARK(ClipDetections)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
