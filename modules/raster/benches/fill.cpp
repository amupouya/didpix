#include "check.hpp"
#include <didpix/raster/fill.hpp>

namespace didpix::raster {
namespace {
void FillRectangle(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    geo::Polys polygons{{{{0, 0}, {32, 0}, {32, double(n)}, {0, double(n)}}, {}}};
    mask::Shape grid{32, n};
    Fill fill(polygons, grid, 4);
    bench::measure(state, n, [&] {
        auto result = fill.runs(mask::full(grid), n);
        return result.spans().size() == n && result.spans().back().y == n - 1;
    });
}

BENCHMARK(FillRectangle)->Arg(64)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::raster
