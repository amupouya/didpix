#include "check.hpp"
#include <didpix/apps/debugger/spatial.hpp>

namespace didpix::apps::debugger {
namespace {
void RecoverVoxelMembers(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<scene::Id> ids;
    for (unsigned i = 1; i <= n; ++i) {
        ids.push_back(i);
    }
    scene::Attributes attrs({1, 3, 7}, n, {}, ids);
    std::vector<geo::Point3> points(n, {.1, 0, 0});
    scene::Sweep sweep{points, attrs, geo::Pose({1}, {1})};
    auto groups = pipe::thin({&sweep, 1}, geo::Grid3({2, 1, 1}, {}, {1, 1, 1}), n);
    auto layer = voxel_links(6, {1, 8, 7}, groups);
    bench::measure(state, n, [&] {
        auto r = follow({Kind::voxel, 1, 8, 7, 0}, {&layer, 1}, true);
        return r.endpoints.size() == n && r.endpoints.back().id == n;
    });
}

BENCHMARK(RecoverVoxelMembers)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::debugger
