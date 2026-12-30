#include "check.hpp"
#include <didpix/apps/review/queue.hpp>

namespace didpix::apps::review {
namespace {
void SampleQueue(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({{{1, i}, 1}, 5, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    Config config{4, 5, {n / 4}, state.range(1) ? Mode::ranked : Mode::uniform};
    bench::measure(state, n, [&] {
        auto queue = choose(scope, config);
        return queue.items.size() == n / 4 && queue.excluded.empty();
    });
}

BENCHMARK(SampleQueue)->ArgsProduct({{64, 4096}, {0, 1}});
} // namespace
} // namespace didpix::apps::review
