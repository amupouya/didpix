#include "check.hpp"
#include <didpix/mask/runs.hpp>

namespace didpix::mask {
namespace {
void ScanOccupancy(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Run> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({0, i, 1, 16});
    }
    Runs mask({32, n}, std::move(rows));
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (unsigned i = 0; i < n; ++i) {
            hits += mask.occupied({i % 32, i});
        }
        return hits == 15 * (n / 32);
    });
}

BENCHMARK(ScanOccupancy)->Arg(64)->Arg(4096)->Arg(262144);
} // namespace
} // namespace didpix::mask
