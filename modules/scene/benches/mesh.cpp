#include "check.hpp"
#include <didpix/scene/mesh.hpp>

namespace didpix::scene {
namespace {
void SampleTriangle(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Surface surface(geo::Mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}}, {{0, 1, 2}}),
                    Attributes({1, 3, 7}, 3), Attributes({1, 3, 7}, 1, {}, {81}));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (surface.sample(0, {.5, .25, .25}).face.index != 81) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SampleTriangle)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
