#include "check.hpp"
#include <didpix/apps/annotator/track.hpp>

namespace didpix::apps::annotator {
namespace {
void PinTimelineFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<media::Stamp> stamps;
    for (unsigned i = 0; i < n; ++i) {
        stamps.push_back({i});
    }
    media::Timeline video({1, 1000}, stamps);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto pin = frame(video, 2, i);
            if (pin.ordinal != i || pin.time != int64_t(i) * 1000000) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(PinTimelineFrames)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
