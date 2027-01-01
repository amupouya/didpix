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

void TrackCrowd(benchmark::State &state) {
    const size_t n = state.range(0), columns = state.range(1);
    std::vector<geo::XYXY> boxes;
    for (size_t i = 0; i < n; ++i) {
        // Zero columns gives a fully overlapping projection on both axes.
        const double x = columns ? double(i % columns) : double(i) / n;
        const double y = columns ? double(i / columns) : 0;
        boxes.push_back({x, y, x + 8, y + 8});
    }
    bench::measure(state, n * 8, [&] {
        Tracker tracker;
        for (size_t i = 0; i < 8; ++i) {
            auto ids = tracker.update(i, boxes);
            if (ids.size() != n || ids.front() != 1 || ids.back() != n) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(TrackCrowd)
    ->Args({1024, 0})
    ->Args({1024, 32})
    ->Args({2048, 1})
    ->Args({4096, 256})
    ->UseRealTime();

BENCHMARK(TrackAdjacentFrames)->Arg(32)->Arg(512)->UseRealTime();
} // namespace
} // namespace didpix::predict
