#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/tiles.hpp>

namespace didpix::apps::autolabel {
namespace {
void CollectWindows(benchmark::State &state) {
    auto t = test::ticket();
    auto live = test::live(t);
    const int size = state.range(0);
    predict::Grid grid{512, 512, 64, 64, 65536};
    const auto n = predict::Windows(size, size, grid).size();
    bench::measure(state, n, [&] {
        Tiles tiles(t, size, size, grid);
        for (size_t i = 1; i <= n; ++i) {
            auto w = tiles.windows()[i - 1];
            double x = w.x, y = w.y;
            tiles.add(i, {{{3, 2}, i, 0, {7, .75, 0}, {x, y, x + 2, y + 2}}});
        }
        auto out = std::move(tiles).finish(live, {.nms = {.max_kept = n}});
        return out.selected.selection.kept.size() == n && out.unresolved.empty();
    });
}

BENCHMARK(CollectWindows)->Arg(8192)->Arg(65536);
} // namespace
} // namespace didpix::apps::autolabel
