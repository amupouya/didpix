#include "check.hpp"
#include <didpix/apps/cleaner/duplicates.hpp>

namespace didpix::apps::cleaner {
namespace {
void FindExactPrintPairs(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Print> input;
    for (unsigned i = 0; i < n; ++i) {
        input.push_back({{{1, i}, 1}, img::Hash(i / 2) * 0x9e3779b97f4a7c15ULL});
    }
    bench::measure(state, n, [&] {
        auto pairs = candidates(input, 0);
        return pairs.size() == n / 2;
    });
}

void SearchPrintBands(benchmark::State &state) {
    const size_t n = state.range(0);
    std::vector<Print> input;
    for (size_t i = 0; i < n; ++i) {
        input.push_back({{{1, i}, 1}, img::Hash(i / 2) * 0x9e3779b97f4a7c15ULL});
    }
    bench::measure(state, n, [&] {
        auto pairs = candidates(input, 3);
        return pairs.size() == n / 2 && pairs.back().second.key.id == n - 1;
    });
}

BENCHMARK(SearchPrintBands)->Arg(4096)->Arg(65536);

BENCHMARK(FindExactPrintPairs)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::cleaner
