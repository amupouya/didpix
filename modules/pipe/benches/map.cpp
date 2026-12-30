#include "check.hpp"
#include <didpix/pipe/map.hpp>

namespace didpix::pipe {
namespace {
void MapLetterboxCenters(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    geo::Extent2 source{4, 2}, target{6, 6};
    auto padding = geo::letterbox(source, target);
    Path path({3, 4}, source, {{9, padded_map(source, target, padding)}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (path.forward({1, 1}) != geo::Point2{1.5, 2.5}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MapLetterboxCenters)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe
