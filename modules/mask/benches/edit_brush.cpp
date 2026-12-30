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
} // namespace
} // namespace didpix::mask
