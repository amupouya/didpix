#include "check.hpp"
#include <didpix/apps/annotator/spatial.hpp>

namespace didpix::apps::annotator {
namespace {
void RepositionCuboid(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Space space{1, ann::SpaceKind::physical, scene::Source{2, 3, 4}, 5, geo::Frame{1, .001}};
    ann::Attachment box{6, {7, 8}, 9, space, geo::Cuboid{{0, 0, 2000}, {1000, 1000, 1000}}};
    Camera camera{{{{7, 8}, 2, 4, 0, 1}, 2, ann::Override{ann::Visibility::occluded, 1, 1}},
                  scene::Alignment{geo::Pose({1, .001}, {2}), 5, 6},
                  scene::Optics{geo::Camera(10, 10, 5, 5), {20, 20}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto moved = reposition(box, camera, {10, 5});
            if (moved.center.z != 2000 || moved.center.x != 1000) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RepositionCuboid)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
