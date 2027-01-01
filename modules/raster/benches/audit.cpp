#include "check.hpp"
#include <didpix/raster/audit.hpp>

namespace didpix::raster {
namespace {
void CheckFractionalCoverage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto side = double(n);
    const geo::Polys source{{{{.25, 0}, {side - .25, 0}, {side - .25, side}, {.25, side}}, {}}};
    std::vector<mask::Run> rows;
    for (unsigned y = 0; y < n; ++y) {
        rows.push_back({0, y, 0, n});
    }
    const mask::Runs actual({n, n}, std::move(rows));
    // Rounding adds two strips of width 1/4 along the vertical edges.
    bench::measure(state, n, [&] {
        const auto delta = audit(source, actual, mask::full(actual.shape()), {n, 4});
        return delta.added_area == side * .5 && delta.missing_area == 0 &&
               delta.clipped_area == 0 && delta.sampled == Topology{1, 0};
    });
}

BENCHMARK(CheckFractionalCoverage)->Arg(4096)->Arg(65536);

void CheckStaircase(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto side = double(n);
    const geo::Polys source{{{{0, 0}, {side, side}, {0, side}}, {}}};
    std::vector<mask::Run> rows;
    rows.reserve(n);
    for (unsigned y = 0; y < n; ++y) {
        rows.push_back({0, y, 0, y + 1});
    }
    const mask::Runs actual({n, n}, std::move(rows));
    // The mask covers the triangle and exactly half of each diagonal cell.
    bench::measure(state, n, [&] {
        const auto delta = audit(source, actual, mask::full(actual.shape()), {n, 2 * n + 2});
        return delta.added_area == side * .5 && delta.missing_area == 0 &&
               delta.clipped_area == 0 && delta.sampled == Topology{1, 0};
    });
}

BENCHMARK(CheckStaircase)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::raster
