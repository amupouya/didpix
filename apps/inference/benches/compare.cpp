#include "check.hpp"
#include <didpix/apps/inference/compare.hpp>
#include "sequence.hpp"

namespace didpix::apps::inference {
namespace {
void CompareFrames(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const auto first = fixture::sequence(n);
    auto second = fixture::sequence(n);
    second.predictions.back().regions.front().score.value = .5;
    bench::measure(state, n, [&] {
        auto result = compare(first, second);
        return result.decoded_changes.size() == 1 && result.decoded_changes.front() == n - 1 &&
               result.selected_changes.size() == 1 && result.selected_changes.front() == n - 1;
    });
}

BENCHMARK(CompareFrames)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::inference
