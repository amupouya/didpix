#include "check.hpp"
#include <didpix/media/live.hpp>

namespace didpix::media {
namespace {
void DrainVirtualCameras(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Feed source{SourceKind::pattern, "", 2};
    bench::measure(state, 10 * n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            Live feed(source);
            size_t frames = 0;
            while (auto frame = feed.next()) {
                if (frame->stamp.pts != frames++) {
                    return false;
                }
            }
            if (frames != 10 || feed.backlog().dropped) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DrainVirtualCameras)->Arg(8)->Arg(64);
} // namespace
} // namespace didpix::media
