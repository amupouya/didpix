#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void ConvertDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    std::vector<XYWH> out(n);
    bench::measure(state, n, [&] {
        convert(boxes, out);
        return out.back() == XYWH{0, 0, 8, 4};
    });
}

BENCHMARK(ConvertDetections)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
