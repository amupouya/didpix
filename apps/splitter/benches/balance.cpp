#include "check.hpp"
#include <didpix/apps/splitter/balance.hpp>

namespace didpix::apps::splitter {
namespace {
void ScoreClassBalance(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{8, i}, 1}});
    }
    data::Partition parts[] = {{7}, {9}};
    std::vector<data::Support> support;
    for (unsigned i = 0; i < n; ++i) {
        support.push_back({rows[i].member, i % 16, 1});
    }
    Weight shares[] = {{7, 1}, {9, 1}};
    auto seed = locks(rows, {}, nullptr, {parts});
    auto desired = targets(n, shares);
    bench::measure(state, n, [&] {
        Balance scores(seed, desired, support, {});
        return scores.rarity(n - 1) == n / 16;
    });
}

BENCHMARK(ScoreClassBalance)->Arg(2048)->Arg(32768);
} // namespace
} // namespace didpix::apps::splitter
