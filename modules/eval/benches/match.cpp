#include "check.hpp"
#include <didpix/eval/match.hpp>

namespace didpix::eval {
namespace {
void OrderedMatches(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Prediction> p;
    std::vector<Truth> refs;
    for (unsigned i = 0; i < n; ++i) {
        p.push_back({{i, 1}, i % 8, .9});
        refs.push_back({{i, 2}, i % 8});
    }
    auto score = [](size_t i, size_t j) { return i == j ? 1. : 0.; };
    bench::measure(state, n, [&] {
        auto m = match(p, refs, score);
        return m.samples == n && m.counts == Counts{n, 0, 0} && m.pairs == n;
    });
}

BENCHMARK(OrderedMatches)->Arg(4096)->Arg(65536);

void ReverseRanking(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Prediction> p;
    std::vector<Truth> refs;
    for (unsigned i = 0; i < n; ++i) {
        p.push_back({{i, 1}, i % 8, .9});
        refs.push_back({{i, 2}, i % 8});
    }
    auto score = [](size_t i, size_t j) { return i == j ? 1. : 0.; };
    for (unsigned i = 0; i < n; ++i) {
        p[i].score = double(i + 1) / n;
    }
    bench::measure(state, n, [&] {
        auto m = match(p, refs, score);
        return m.counts.tp == n && m.events.front().predicted->key.sample == n - 1;
    });
}

BENCHMARK(ReverseRanking)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
