#include "check.hpp"
#include <didpix/geo/warp.hpp>

namespace didpix::geo {
namespace {
void ShearRegions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Map2 m({1, 1, 0, 0, 1, 0, 0, 0, 1});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (warp(m, XYXY{0, 0, 4, 2}).envelope != XYXY{0, 0, 6, 2}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ShearRegions)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
