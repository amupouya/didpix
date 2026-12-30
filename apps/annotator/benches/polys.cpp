#include "check.hpp"
#include <didpix/apps/annotator/polys.hpp>

namespace didpix::apps::annotator {
namespace {
void CutPolygonHoles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    geo::Polys p{{{{0, 0}, {6, 0}, {6, 6}, {0, 6}, {0, 0}}, {}}};
    geo::Ring ring{{1, 1}, {1, 3}, {3, 3}, {3, 1}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto q = hole(p, 0, ring);
            if (q.front().holes.size() != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(CutPolygonHoles)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::annotator
