#include "check.hpp"
#include <didpix/geo/mesh.hpp>

namespace didpix::geo {
namespace {
void TriangleAreas(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Mesh m({{1, 2, 3}, {4, 2, 3}, {1, 6, 3}, {1, 2, 8}}, {{0, 1, 2}, {0, 1, 3}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto face = m.measure(i % 2);
            if (face.normal != (i % 2 ? Vec3{0, -1, 0} : Vec3{0, 0, 1})) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(TriangleAreas)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
