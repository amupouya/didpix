#include "check.hpp"
#include <didpix/data/select.hpp>

namespace didpix::data {
namespace {
void ComplementEvenSamples(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    Snapshot s({{1, 1}}, rows);
    std::vector<Subject> items;
    for (unsigned i = 0; i < n; i += 2) {
        items.push_back({rows[i].ref});
    }
    Selection even(s.version(), Level::sample, items);
    bench::measure(state, n, [&] {
        auto r = even.complement(s);
        return r.items().size() == n / 2 && r.items().front().sample.key.id == 1 &&
               r.items().back().sample.key.id == n - 1;
    });
}

BENCHMARK(ComplementEvenSamples)->Arg(4096)->Arg(65536);

void RankSampleScores(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    std::vector<Subject> items;
    std::vector<Cell> scores;
    for (unsigned i = 0; i < n; ++i) {
        items.push_back({rows[i].ref});
        scores.push_back({items.back(), double(i)});
    }
    Selection all({1, 1}, Level::sample, items);
    Column c{{7, 0}, 0, {1, 1}, 4, scores};
    bench::measure(state, n, [&] {
        auto r = all.ranked(c, true);
        return r.items().size() == n && r.items().front().sample.key.id == n - 1 &&
               r.items().back().sample.key.id == 0;
    });
}

BENCHMARK(RankSampleScores)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data
