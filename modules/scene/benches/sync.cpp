#include "check.hpp"
#include <didpix/scene/sync.hpp>

namespace didpix::scene {
namespace {
void MatchCameraTicks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({i + 1, Time(i), 0});
    }
    Sensor camera{1, 3, Kind::camera, {1}, Clock(1, 1000000000)};
    Series series(camera, samples);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto r = match(series, {0, Time(i), 0});
            if (!r.record || r.record->sample.id != i + 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MatchCameraTicks)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
