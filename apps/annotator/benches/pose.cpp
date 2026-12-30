#include "check.hpp"
#include <didpix/apps/annotator/pose.hpp>

namespace didpix::apps::annotator {
namespace {
void MirrorJointVisibility(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Skeleton s({{1, "left", 2, true}, {2, "right", 1, true}});
    Joint joints[]{{1, geo::Point2{3, 5}, ann::Visibility::occluded},
                   {2, {}, ann::Visibility::outside}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = pose(s, joints, 10);
            if (r.geometry.size() != 1 || r.geometry[0].point != geo::Point2{7, 5}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(MirrorJointVisibility)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
