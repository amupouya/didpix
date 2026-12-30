#include "check.hpp"
#include <didpix/geo/mesh.hpp>

namespace didpix::geo {
namespace {
void VoxelizeFaces(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Mesh m({{.1, .1, 1}, {1.6, .1, 1}, {.1, 1.6, 1}}, {{0, 1, 2}, {2, 1, 0}});
    Grid3 grid({2, 2, 2}, {}, {1, 1, 1});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (m.voxels(grid, {100, 12}).size() != 12) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(VoxelizeFaces)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::geo
