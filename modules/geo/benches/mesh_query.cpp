#include "check.hpp"
#include <didpix/geo/mesh.hpp>

namespace didpix::geo {
namespace {
void CastSurfaceRays(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Mesh m({{0, 0, 2}, {4, 0, 2}, {0, 4, 2}}, {{0, 1, 2}});
    std::vector<Ray> rays(n, {{1, 2, 8}, {0, 0, -3}});
    std::vector<std::optional<SurfaceHit>> out(n);
    bench::measure(state, n, [&] {
        m.hit(rays, out);
        return out.back() && out.back()->distance == 6;
    });
}

BENCHMARK(CastSurfaceRays)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
