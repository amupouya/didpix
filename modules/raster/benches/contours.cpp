#include "check.hpp"
#include <didpix/raster/contours.hpp>

namespace didpix::raster {
namespace {
void TraceIslands(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<mask::Run> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({0, 2 * i, 0, 512});
    }
    const mask::Runs input({512, 2 * n}, std::move(rows));
    bench::measure(state, n, [&] {
        const auto polys = contours(input, mask::full(input.shape()), {n, 4 * n});
        return polys.size() == n && polys.back().shell.size() == 4 && polys.front().holes.empty();
    });
}

BENCHMARK(TraceIslands)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::raster
