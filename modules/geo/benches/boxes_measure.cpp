#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void MeasureBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {-1, 2, 4, 8});
    std::vector<BoxMetrics> result(n);
    bench::measure(state, n, [&] {
        measure(boxes, result);
        benchmark::ClobberMemory();
        return result.back().area == 30;
    });
}

BENCHMARK(MeasureBoxes)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::geo
