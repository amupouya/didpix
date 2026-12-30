#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void RegionIoU(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Polys region{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {{{2, 2}, {6, 2}, {6, 4}, {2, 4}}}}};
    Polys b{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (overlap(region, b).iou != .9) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RegionIoU)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::geo
