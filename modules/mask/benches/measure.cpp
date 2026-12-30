#include "check.hpp"
#include <didpix/mask/measure.hpp>

namespace didpix::mask {
namespace {
void MeasureCheckerboard(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Shape grid{n, n};
    std::vector<std::uint8_t> bytes(cells(grid));
    for (unsigned y = 0; y < n; ++y) {
        for (unsigned x = 0; x < n; ++x) {
            bytes[y * n + x] = (x + y) % 2;
        }
    }
    const auto input = dense(bytes, grid);
    const Metrics expected{cells(grid) / 2, full(grid), Center{n * .5, n * .5, .5}};
    bench::measure(state, cells(grid), [&] { return measure(input) == expected; });
}

BENCHMARK(MeasureCheckerboard)->Arg(1024)->Arg(4096)->Arg(8192);
} // namespace
} // namespace didpix::mask
