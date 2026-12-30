#include "check.hpp"
#include <didpix/geo/cuboids.hpp>

namespace didpix::geo {
namespace {
void ClipHalfSolid(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Cuboid cube{{}, {2, 2, 2}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto half = clip(cube, {{}, {2, 0, 0}});
            if (half.volume != 4 || half.faces.size() != 6) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ClipHalfSolid)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::geo
