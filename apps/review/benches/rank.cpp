#include "check.hpp"
#include <didpix/apps/review/rank.hpp>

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
} // namespace
} // namespace didpix::apps::review
