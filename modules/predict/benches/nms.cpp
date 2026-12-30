#include "check.hpp"
#include <didpix/predict/nms.hpp>

namespace didpix::predict {
namespace {
void SuppressDuplicates(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Region> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{1, 2}, 0, i, {8, .9, 1}, {0, 0, 10, 10}});
    }
    bench::measure(state, n, [&] {
        auto out = nms(rows);
        return out.kept.size() == 1 && out.suppressed.size() == n - 1;
    });
}

BENCHMARK(SuppressDuplicates)->Arg(64)->Arg(4096);

// Each block is a permutation of all 64 scores. The earliest maximum
// must suppress every other duplicate, including later ties.
void UnsortedDuplicates(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Region> rows;
    rows.reserve(n);
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{1, 2}, 0, i, {8, double((i * 17) % 64) / 64, 1}, {0, 0, 10, 10}});
    }
    bench::measure(state, n, [&] {
        auto result = nms(rows);
        return result.kept.size() == 1 && result.kept.front() == 15 &&
               result.suppressed.size() == n - 1;
    });
}

BENCHMARK(UnsortedDuplicates)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::predict
