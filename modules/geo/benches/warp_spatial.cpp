#include "check.hpp"
#include <didpix/geo/warp.hpp>

namespace didpix::geo {
namespace {
void TransformCuboids(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Pose pose({1, .001, Hand::left}, {2, 1}, axis_angle({1, 2, 3}, .77), {4, 5, 6});
    std::vector<Cuboid> a(n, {{}, {1000, 1000, 1000}}), b(n);
    bench::measure(state, n, [&] {
        warp(pose, a, b);
        return b.back().center == Point3{4, 5, 6};
    });
}

BENCHMARK(TransformCuboids)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
