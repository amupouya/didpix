#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void IntersectEdges(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Segment2 a{{0, 0}, {4, 0}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (intersect(a, {{3, 0}, {1, 0}}).kind != HitKind::interval) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(IntersectEdges)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
