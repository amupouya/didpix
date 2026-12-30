#include "check.hpp"
#include <didpix/apps/augmentor/spatial.hpp>

namespace didpix::apps::augmentor {
namespace {
void ReframePointCloud(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto movement = motion({1, 3, 4, 0, 9, 0, true}, {1, 4},
                           {pipe::Motion::reframe, {1}, {2}, {0, 0, 1}, {}, {3, 3}});
    std::vector<geo::Point3> points(n, {0, 0, 5});
    bench::measure(state, n, [&] {
        auto r = spatial(movement, {1, 4}, points, {}, {});
        return r.points.size() == n && r.points.back() == geo::Point3{3, 0, 5};
    });
}

BENCHMARK(ReframePointCloud)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::augmentor
