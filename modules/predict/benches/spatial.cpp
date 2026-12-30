#include "check.hpp"
#include <didpix/predict/spatial.hpp>
#include <array>

namespace didpix::predict {
namespace {
void RestoreCuboids(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const std::array<float, 9> row{100, 0, 0, 100, 200, 400, 0, .75f, 0};
    std::vector<float> values;
    values.reserve(n * row.size());
    for (size_t i = 0; i < n; ++i) {
        values.insert(values.end(), row.begin(), row.end());
    }
    const Matrix matrix(values, n, row.size());
    const Classes classes(ann::Schema(1, {{42, "car"}}), {{42}}, Activation::probability);
    const geo::Pose pose({1, .01}, {2}, {}, {3, 0, 0});
    bench::measure(state, n, [&] {
        const auto out = volumes(matrix, classes, pose, Anchor::lower_z);
        return out.size() == n && out.front().frame.id == 2 &&
               out.back().box.center == geo::Point3{4, 0, 2} && geo::volume(out.back().box) == 8;
    });
}

BENCHMARK(RestoreCuboids)->Arg(8192)->Arg(131072);
} // namespace
} // namespace didpix::predict
