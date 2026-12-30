#include "check.hpp"
#include <didpix/scene/calib.hpp>

namespace didpix::scene {
namespace {
void FindCalibrationIntervals(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Sensor laser{8, 1, Kind::lidar, {1, .001}};
    geo::Pose pose(laser.frame, {5}, {}, {2, 0, 0});
    History h(laser, {{2, 0, 10, 20, pose}, {1, 0, 0, 10, pose}});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto row = h.at(0, i % 20);
            if (!row || row->version != 1 + (i % 20) / 10) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(FindCalibrationIntervals)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
