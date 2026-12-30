#include "check.hpp"
#include <didpix/media/time.hpp>

namespace didpix::media {
namespace {
void SeekFrameTimestamps(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stamp> frames;
    for (unsigned i = 0; i < n; ++i) {
        frames.push_back({i, 1, i % 30 == 0});
    }
    Timeline t({1, 1000}, frames);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto frame = t.seek(int64_t(i) * 1000000, Seek::exact);
            if (!frame || frame->ordinal != i) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SeekFrameTimestamps)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::media
