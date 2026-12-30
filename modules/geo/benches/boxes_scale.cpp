#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void NormalizeBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    std::vector<XYXY> out(n);
    bench::measure(state, n, [&] {
        normalize(boxes, {16, 16}, out);
        return out.back() == XYXY{0, 0, .5, .25};
    });
}

BENCHMARK(NormalizeBoxes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
