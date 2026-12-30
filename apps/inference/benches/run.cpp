#include "check.hpp"
#include <didpix/apps/inference/run.hpp>
#include "sequence.hpp"

namespace didpix::apps::inference {
namespace {
void RestoreFrames(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const auto source = fixture::sequence(n);
    const auto schema = test::schema();
    bench::measure(state, n, [&] {
        const auto snapshot = restore(*source.profile, schema, source.keys, source.predictions);
        return snapshot.predictions.size() == n && snapshot.predictions.back().id == n &&
               snapshot.keys.back().ordinal == n - 1;
    });
}

BENCHMARK(RestoreFrames)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::inference
