#include "check.hpp"
#include <didpix/geo/camera.hpp>

namespace didpix::geo {
namespace {
void DistortBrownRays(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Camera camera{500, 500, 0, 0, {Lens::brown, {.1, 0, .01, .02, 0}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto p = camera.distort({1, 0});
            if (p.x < 1.159999 || p.x > 1.160001 || p.y != .01) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DistortBrownRays)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
