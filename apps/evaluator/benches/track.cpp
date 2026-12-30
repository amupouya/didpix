#include "check.hpp"
#include <didpix/apps/evaluator/track.hpp>
#include "dataset.hpp"

namespace didpix::apps::evaluator {
namespace {
void ScoreLongTrack(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    fixture::Dataset data(n);
    Detection d(data.evidence());
    std::vector<Instant> timeline;
    for (unsigned i = 0; i < n; ++i) {
        timeline.push_back({data.frames[i].ref, i});
    }
    bench::measure(state, n, [&] {
        auto r = track(d, timeline, 5);
        return r.score.mota.value == 1 && r.switch_samples.empty();
    });
}

BENCHMARK(ScoreLongTrack)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::evaluator
