#include "check.hpp"
#include <didpix/apps/review/spatial.hpp>

namespace didpix::apps::review {
namespace {
void residuals(benchmark::State &state, bool mixed) {
    const auto n = static_cast<unsigned>(state.range(0));
    scene::Optics optics{geo::Camera(10, 10, 5, 5), {20, 20}};
    scene::Alignment alignment{geo::Pose({1}, {2}), 3, 4};
    Observation row{{{{7, 2}, 1, 2, 0, 20},
                     5,
                     ann::Override{ann::Visibility::occluded, 8, 1},
                     ann::Evidence{scene::Sight::visible, 3}},
                    geo::Point3{0, 0, 2},
                    geo::Point2{8, 9},
                    2.5,
                    1,
                    7,
                    9};
    std::vector<Observation> rows(n, row);
    if (mixed) {
        for (unsigned i = 0; i < n; i += 4) {
            rows[i].view.sample.reset();
            rows[i].view.projection.reset();
            rows[i + 1].point.reset();
            rows[i + 2].depth_m.reset();
        }
    }
    std::vector<Residual> out(n);
    bench::measure(state, n, [&] {
        spatial(optics, alignment, rows, out, {4, .25, 18});
        return out.back().pixels == 5 && out.back().meters == .5 && (!mixed || !out.front().meters);
    });
}

void MeasureSensorResiduals(benchmark::State &state) {
    residuals(state, false);
}

void MeasureSensorGaps(benchmark::State &state) {
    residuals(state, true);
}

BENCHMARK(MeasureSensorResiduals)->Arg(4096)->Arg(65536)->Arg(262144);
BENCHMARK(MeasureSensorGaps)->Arg(262144);
} // namespace
} // namespace didpix::apps::review
