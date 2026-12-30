#include "check.hpp"
#include <didpix/apps/inference/sample.hpp>

namespace didpix::apps::inference {
namespace {
void SelectTimestamps(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::vector<media::Stamp> stamps;
    stamps.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        stamps.push_back({static_cast<int64_t>(i)});
    }
    const media::Timeline timeline({1, 1000}, stamps);
    bench::measure(state, n, [&] {
        const auto result = sample(timeline, {.spacing_ns = 4000000});
        return result.order.size() == n / 4 && result.order.back() == n - 4 &&
               result.excluded == 3 * n / 4;
    });
}

BENCHMARK(SelectTimestamps)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::inference
