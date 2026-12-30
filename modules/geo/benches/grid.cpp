#include "check.hpp"
#include <didpix/geo/grid.hpp>

namespace didpix::geo {
namespace {
void LocateVoxelBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Grid3 grid{{4, 3, 2}, {-5, -2, 1}, {2, 1, .5}};
    std::vector<Point3> p(n, {-3, -1, 1.5});
    std::vector<std::optional<Cell>> out(n);
    bench::measure(state, n, [&] {
        grid.locate(p, out);
        return out.back() == Cell{1, 1, 1};
    });
}

BENCHMARK(LocateVoxelBatch)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
