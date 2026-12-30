#include "check.hpp"
#include <didpix/scene/sensor.hpp>

namespace didpix::scene {
namespace {
void OrderSensorRecords(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({i + 1, Time(i), 0});
    }
    Sensor camera{1, 3, Kind::camera, {1}, Clock(1, 1000000000)};
    bench::measure(state, n, [&] {
        Series series(camera, samples);
        return series.records().size() == n && series.eligible(0).size() == n;
    });
}

BENCHMARK(OrderSensorRecords)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
