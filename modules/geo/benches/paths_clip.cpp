#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void ClipPolyline(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    std::vector<PathClip<Point2>> out(n);
    bench::measure(state, n, [&] {
        clip(p, {.5, -1}, {double(n), 1}, out);
        return out[0].t0 == .5 && out[0].kind == HitKind::interval;
    });
}

BENCHMARK(ClipPolyline)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
