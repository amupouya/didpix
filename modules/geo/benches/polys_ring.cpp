#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void ContourWinding(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Ring r{{-2, -1}, {3, -1}, {3, 2}, {-2, 2}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (winding(r) != Winding::counterclockwise) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ContourWinding)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
