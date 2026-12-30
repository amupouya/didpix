#include "check.hpp"
#include <didpix/eval/pose.hpp>

namespace didpix::eval {
namespace {
void LandmarkErrors(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Joint<geo::Point2>> points;
    for (unsigned i = 0; i < n; ++i) {
        points.push_back({i, {0, 0}, geo::Point2{3, 4}});
    }
    bench::measure(state, n, [&] {
        auto out = landmarks(points, 5);
        return out.mean_distance.value == 5 && out.pck.value == 1;
    });
}

BENCHMARK(LandmarkErrors)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
