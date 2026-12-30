#include "check.hpp"
#include <didpix/pipe/replay.hpp>

namespace didpix::pipe {
namespace {
void MatchRecordedCrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Type gray{Kind::image, "HW", "u8"};
    const RunKey key{1,
                     99,
                     5,
                     0,
                     false,
                     7,
                     "cpu",
                     0,
                     {{0, 5, 6, {120, 100}, gray}},
                     {{1, {9, 1}, 3, {{3, DrawKind::crop}}}}};
    const Recording recording(
        key, {{1, false, {{scope(key, 1, 3), CropChoice{Window{0, 0, 30, 120}, 1, false}}}}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto matched = recording.match(key);
            if (matched.indices.at(0) != 0) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MatchRecordedCrops)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe
