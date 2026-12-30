#include "check.hpp"
#include <didpix/predict/score.hpp>
#include <cmath>

namespace didpix::predict {
namespace {
void RankClasses(benchmark::State &state) {
    const auto width = static_cast<size_t>(state.range(0));
    const auto top = static_cast<size_t>(state.range(1));
    const auto n = static_cast<size_t>(state.range(2));
    std::vector<Channel> channels(width, Channel{7});
    channels.front().label.reset();
    const Classes model(ann::Schema(1, {{7, "target"}}), std::move(channels), Activation::softmax);
    std::vector<float> logits(width, 0);
    logits.front() = logits.back() = 1;
    const auto expected = 1.0 / (2 + (width - 2) / std::exp(1.));
    std::vector<Score> row;
    bench::measure(state, n * width, [&] {
        for (size_t i = 0; i < n; ++i) {
            model.rank(logits, row, top);
            if (row.size() != top || row.front().channel != width - 1 ||
                std::abs(row.front().value - expected) > 1e-12 ||
                (top > 1 && row.back().channel != top - 1)) {
                return false;
            }
        }
        return true;
    });
    state.counters["scratch_bytes"] = static_cast<double>(row.capacity() * sizeof(Score));
}

BENCHMARK(RankClasses)->Args({80, 1, 65536})->Args({1000, 1, 8192})->Args({1000, 5, 8192});
} // namespace
} // namespace didpix::predict
