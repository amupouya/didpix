#include "check.hpp"
#include <didpix/apps/playground/align.hpp>

namespace didpix::apps::playground {
namespace {
void ProjectLidarSweep(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    scene::Optics optics{geo::Camera(10, 10, 5, 4), {10, 8}};
    scene::History lidar({1, 1, scene::Kind::lidar, {1}}, {{4, 0, 0, 10, geo::Pose({1}, {4})}});
    scene::History camera({1, 2, scene::Kind::camera, {2}},
                          {{7, 0, 0, 10, geo::Pose({2}, {4}), optics}});
    auto a = align({lidar, {1, 4}}, {camera, {2, 4}}).value();
    std::vector<geo::Point3> points(n, {0, 0, 5});
    for (unsigned i = 1; i < n; i += 2) {
        points[i].z = -1;
    }
    bench::measure(state, n, [&] {
        auto p = project(a, points);
        return p.points[0].pixel == geo::Point2{5, 4} && p.behind == n / 2;
    });
}

BENCHMARK(ProjectLidarSweep)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::playground
