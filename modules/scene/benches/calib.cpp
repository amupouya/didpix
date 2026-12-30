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

// Keep the original batch API under measurement as projection is shared
// by camera-only callers and consumers that also need signed depth.
void ProjectBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    const geo::Pose pose({1, .001}, {2}, {}, {0, 0, 1});
    const std::vector<geo::Point3> points(n, {0, 0, 2000});
    std::vector<Projection> output(n);
    bench::measure(state, n, [&] {
        project(lens, pose, points, output);
        return output.back().pixel == geo::Point2{4, 3} && output.front().status == Sight::visible;
    });
}

BENCHMARK(ProjectBatch)->Arg(65536)->Arg(262144);

void ProjectRotated(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    const geo::Pose pose({1, .001}, {2}, geo::Rotation(0, 0, 0, 1), {0, 0, 1});
    std::vector<geo::Point3> points(n);
    for (unsigned i = 0; i < n; ++i) {
        points[i] = {double(i % 1024), double(i % 512), 2000};
    }
    std::vector<Projection> output(n);
    bench::measure(state, n, [&] {
        project(lens, pose, points, output);
        return output.front().pixel == geo::Point2{4, 3} && output.back().status == Sight::visible;
    });
}

BENCHMARK(ProjectRotated)->Arg(262144);

void ProjectWithDepth(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    const geo::Pose pose({1, .001}, {2}, {}, {0, 0, 1});
    const std::vector<geo::Point3> points(n, {0, 0, 2000});
    std::vector<CameraPoint> output(n);
    bench::measure(state, n, [&] {
        const Projector projector(lens, pose);
        for (unsigned i = 0; i < n; ++i) {
            output[i] = projector(points[i]);
        }
        return output.back().image.pixel == geo::Point2{4, 3} && output.back().depth_m == 3;
    });
}

BENCHMARK(ProjectWithDepth)->Arg(65536)->Arg(262144);
} // namespace
} // namespace didpix::scene
