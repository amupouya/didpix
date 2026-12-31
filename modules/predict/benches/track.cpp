#include "check.hpp"
#include <didpix/predict/track.hpp>
#include <algorithm>

namespace didpix::predict {
namespace {
void TrackAdjacentFrames(benchmark::State &state) {
    const auto count = static_cast<size_t>(state.range(0));
    std::vector<geo::XYXY> left, right;
    for (size_t i = 0; i < count; ++i) {
        const double x = 16.0 * i;
        left.push_back({x, 0, x + 8, 8});
        right.push_back({x + 1, 0, x + 9, 8});
    }
    // Each box has exactly one overlapping partner. Reverse the order to
    // distinguish geometric association from retaining positional IDs.
    std::reverse(right.begin(), right.end());
    constexpr size_t frames = 128;
    bench::measure(state, frames * count, [&] {
        Tracker tracker;
        for (size_t frame = 0; frame < frames; ++frame) {
            const auto ids = tracker.update(frame, frame % 2 ? right : left);
            if (ids.size() != count) {
                return false;
            }
            for (size_t i = 0; i < count; ++i) {
                if (ids[i] != (frame % 2 ? count - i : i + 1)) {
                    return false;
                }
            }
        }
        return true;
    });
}

BENCHMARK(TrackAdjacentFrames)->Arg(32)->Arg(512)->UseRealTime();
} // namespace
} // namespace didpix::predict
