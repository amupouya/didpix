#include "check.hpp"
#include <didpix/mask/edit.hpp>

namespace didpix::mask {
namespace {
void DrawDisjointDisks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stamp> stamps;
    for (unsigned i = 0; i < n; ++i) {
        stamps.push_back({{8 * (i % 256) + 4, 8 * (i / 256) + 4}, 3});
    }
    const Shape grid{2048, 8 * (n / 256)};
    bench::measure(state, n, [&] {
        const auto strokes = brush(grid, stamps, Brush::disk, 7 * n);
        return strokes.spans().size() == 7 * n && strokes.spans().front() == Run{0, 1, 4, 5};
    });
}

BENCHMARK(DrawDisjointDisks)->Arg(4096)->Arg(65536);

// A permutation of a power-of-two grid visits every center exactly once.
// Each disk is revisited, so the union must contain only one copy.
void DrawRevisitedDisks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stamp> stamps;
    for (unsigned i = 0; i < 2 * n; ++i) {
        const auto j = (i * 40503u) % n;
        stamps.push_back({{8 * (j % 256) + 4, 8 * (j / 256) + 4}, 3});
    }
    const Shape grid{2048, 8 * (n / 256)};
    bench::measure(state, 2 * n, [&] {
        const auto strokes = brush(grid, stamps, Brush::disk, 14 * n);
        return strokes.spans().size() == 7 * n &&
               strokes.spans().back() == Run{0, grid.height - 1, 2044, 2045};
    });
}

BENCHMARK(DrawRevisitedDisks)->Arg(32768);

} // namespace
} // namespace didpix::mask
