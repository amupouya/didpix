#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void SkewEdges(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Segment3 a{{-1, 0, 0}, {1, 0, 0}}, b{{0, -1, 2}, {0, 1, 2}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (distance(a, b).distance != 2) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SkewEdges)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
