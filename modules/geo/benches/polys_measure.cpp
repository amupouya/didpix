#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void RegionMoments(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Polys region{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {{{2, 2}, {6, 2}, {6, 4}, {2, 4}}}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (measure(region).area != 72) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RegionMoments)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::geo
