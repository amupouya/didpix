#include "check.hpp"
#include <didpix/geo/warp.hpp>

namespace didpix::geo {
namespace {
void ClipProjectivePath(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Map2 m({1, 0, 0, 0, 1, 0, 1, 0, 1});
    Point2 path[]{{0, 0}, {3, 0}};
    PathClip<Point2> pieces[2];
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            warp_clip(m, path, {.5, -1, 2. / 3, 1}, pieces);
            if (pieces[0].kind != HitKind::interval) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ClipProjectivePath)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
