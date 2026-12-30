#include "check.hpp"
#include <didpix/pipe/labels.hpp>

namespace didpix::pipe {
namespace {
void ReframeCuboids(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Space space{1, ann::SpaceKind::physical, {}, {}, geo::Frame{1}};
    ann::Attachment shape{7, {4, 5}, 9, space, geo::Cuboid{{0, 0, 2}, {2, 4, 6}}};
    Label label{{10, 2}, shape, 2};
    geo::Pose pose({1}, {2}, {}, {3, 0, 0});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = label_pose(label, pose);
            if (!r.geometry || std::get<geo::Cuboid>(*r.geometry).center != geo::Point3{3, 0, 2}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ReframeCuboids)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe
