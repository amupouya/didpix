#include "check.hpp"
#include <didpix/apps/review/rank.hpp>
#include <algorithm>

namespace didpix::apps::review {
namespace {
void RankFlaggedSamples(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 1; i <= n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    std::vector<Evidence> input;
    for (auto &sample : samples) {
        input.push_back({sample.ref, {.1, .9, {}}});
    }
    bench::measure(state, n, [&] {
        auto r = rank(scope, input);
        return r.size() == n && r.front().priority == .5;
    });
}

BENCHMARK(RankFlaggedSamples)->Arg(1024)->Arg(16384);

// Eight cohorts, with two distinct signals and one missing signal. Each
// cohort contains the same evenly spaced values in a different input order.
void RankCohorts(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto size = n / 8;
    const bool reversed = state.range(1) != 0;
    std::vector<Sample> samples;
    std::vector<Evidence> input;
    for (unsigned i = 0; i < n; ++i) {
        data::Ref ref{{1, i}, 1};
        samples.push_back({ref, i % 8, 4, Partition::train, true});
        const auto value = double((i / 8 * 73) % size) / (size - 1);
        input.push_back({ref, {value, 1 - value, {}}});
    }
    Scope scope({1, 7}, samples);
    if (reversed) {
        std::reverse(input.begin(), input.end());
    }
    bench::measure(state, n, [&] {
        auto r = rank(scope, input);
        return r.size() == n && r.front().priority == .5;
    });
    const auto r = rank(scope, input);
    for (unsigned i = 0; i < n; ++i) {
        if (r[i].percentile[0] != double((i / 8 * 73) % size) / (size - 1) || r[i].percentile[2]) {
            state.SkipWithError("Wrong within-cohort risk percentile");
            return;
        }
    }
}

BENCHMARK(RankCohorts)->Args({65536, 0})->Args({65536, 1});
} // namespace
} // namespace didpix::apps::review
