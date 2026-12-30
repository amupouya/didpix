#include "check.hpp"
#include <didpix/pipe/spatial.hpp>

namespace didpix::pipe {
namespace {
void ReframePointCloud(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Spatial reframe{Motion::reframe, {7, {1, 2}, geo::Pose({1}, {2}, {}, {3, 0, 0})}};
    std::vector<geo::Point3> points(n, {1, 2, 8}), out(n);
    bench::measure(state, n, [&] {
        move_points(reframe, points, out);
        return out.back() == geo::Point3{4, 2, 8};
    });
}

BENCHMARK(ReframePointCloud)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::pipe
