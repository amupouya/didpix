#include "check.hpp"
#include <didpix/eval/track.hpp>

namespace didpix::eval {
namespace {
void MeasureTrackContinuity(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Event> events;
    events.reserve(n);
    std::vector<Frame> frames;
    for (unsigned i = 0; i < n; ++i) {
        events.push_back({Status::hit, Prediction{{i, 90}, 2, 1}, Truth{{i, 8}, 2}, .8});
        frames.push_back({i, i, false, {&events.back(), 1}});
    }
    bench::measure(state, n, [&] {
        auto r = track(frames);
        return r.switches.empty() && r.counts.tp == n && r.mota.value == 1;
    });
}

BENCHMARK(MeasureTrackContinuity)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
