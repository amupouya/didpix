#include "check.hpp"
#include <didpix/fmt/coco.hpp>
#include <algorithm>

namespace didpix::fmt::coco {
namespace {
void DecodePanopticRgb(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Segment segments[] = {{1, 5, n * n, {0, 0, double(n), double(n)}, false}};
    std::vector<uint8_t> rgb(3 * n);
    for (size_t i = 0; i < rgb.size(); i += 3) {
        rgb[i] = 1;
    }
    bench::measure(state, n * n, [&] {
        auto masks =
            decode({n, n}, segments, [&](auto, auto row) { std::ranges::copy(rgb, row.begin()); });
        return masks.size() == 1 && masks[0].spans().size() == n;
    });
}

BENCHMARK(DecodePanopticRgb)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::fmt::coco
