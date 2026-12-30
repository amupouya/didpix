#include "check.hpp"
#include <didpix/geo/frames.hpp>

namespace didpix::geo {
namespace {
void BuildOrthonormalFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = basis({0, 1, 0}, {-1, 0, 0}, {0, 0, 1});
            if (norm(r.x_axis() - Vec3{0, 1, 0}) > 1e-14) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BuildOrthonormalFrames)->Arg(4096)->Arg(65536);

void TransformSensorBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bool metric = state.range(1) == 1;
    const Pose pose({1, .001}, {2, metric ? 1. : .01}, Rotation(0, 0, 0, 1), {0, 0, 1});
    std::vector<Point3> points(n, {1000, 0, 2000}), out(n);
    const auto expected = metric ? Point3{-1, 0, 3} : Point3{-100, 0, 300};
    bench::measure(state, n, [&] {
        pose.apply(points, out);
        return out.back() == expected;
    });
}

BENCHMARK(TransformSensorBatch)->Args({262144, 1})->Args({262144, 100});
} // namespace
} // namespace didpix::geo
