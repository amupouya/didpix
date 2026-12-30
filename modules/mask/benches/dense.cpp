#include "check.hpp"
#include <didpix/mask/dense.hpp>

namespace didpix::mask {
namespace {
void ScanAlternatingRows(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Shape grid{n, n};
    std::vector<std::uint8_t> bytes(cells(grid));
    for (unsigned y = 0; y < n; y += 2) {
        std::fill_n(bytes.begin() + y * n, n, 1);
    }
    const auto input = dense(bytes, grid);
    bench::measure(state, cells(grid), [&] {
        unsigned rows = 0;
        scan(input, full(grid), [&](Run r) { rows += (r == Run{0, 2 * rows, 0, n}); });
        return rows == n / 2;
    });
}

BENCHMARK(ScanAlternatingRows)->Arg(1024)->Arg(4096)->Arg(8192);
} // namespace
} // namespace didpix::mask
