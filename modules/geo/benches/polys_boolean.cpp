#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void SubtractHoles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Polys base{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {}}},
        hole{{{{2, 2}, {6, 2}, {6, 4}, {2, 4}}, {}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = difference(base, hole);
            if (r.size() != 1 || r.front().holes.size() != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SubtractHoles)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::geo
