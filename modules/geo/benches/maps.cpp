#include "check.hpp"
#include <didpix/geo/maps.hpp>

namespace didpix::geo {
namespace {
void MapPixelCenters(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto m = then(crop({10, 5}), scale(2, 3));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto q = map_point(m, {11, 7});
            if (q.point != Point2{2, 6}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MapPixelCenters)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
