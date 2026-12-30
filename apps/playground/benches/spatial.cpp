#include "check.hpp"
#include <didpix/apps/playground/spatial.hpp>

namespace didpix::apps::playground {
namespace {
void TransformPointSweep(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    pipe::Spatial motion{pipe::Motion::reframe, {7, {1, 2}, geo::Pose({1}, {2}, {}, {3, 0, 0})}};
    std::vector<geo::Point3> points(n, {2, 0, 1});
    bench::measure(state, n, [&] {
        auto s = spatial(motion, points, {}, {}, {});
        return s.points.size() == n && s.points.back().x == 5;
    });
}

BENCHMARK(TransformPointSweep)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::playground
