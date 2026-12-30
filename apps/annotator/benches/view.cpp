#include "check.hpp"
#include <didpix/apps/annotator/view.hpp>

namespace didpix::apps::annotator {
namespace {
void MapZoomedCursor(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto view = View().zoom_at({10, 20}, 4);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (view.source({14, 22}) != geo::Point2{11, 20.5}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MapZoomedCursor)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
