#include "check.hpp"
#include <didpix/apps/augmentor/dropout.hpp>

namespace didpix::apps::augmentor {
namespace {
void SubsampleSweep(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<geo::Point3> points(n, {1, 2, 3});
    std::vector<scene::Id> ids;
    for (unsigned i = 1; i <= n; ++i) {
        ids.push_back(i);
    }
    scene::Attributes attrs({1, 2, 3}, n, {}, ids);
    scene::Sweep sweep{points, attrs, geo::Pose({1}, {1})};
    bench::measure(state, n, [&] {
        auto r = density(sweep, {42}, .5);
        return !r.retained.empty() && !r.removed.empty() &&
               r.retained.size() + r.removed.size() == n;
    });
}

BENCHMARK(SubsampleSweep)->Arg(16384)->Arg(262144);
} // namespace
} // namespace didpix::apps::augmentor
