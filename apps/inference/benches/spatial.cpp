#include "check.hpp"
#include <didpix/apps/inference/spatial.hpp>

#include <array>

namespace didpix::apps::inference {
namespace {
void MatchSensors(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    scene::Rig rig(
        {scene::Series({1, 1, scene::Kind::camera, {1}}, std::array{scene::Sample{1, 10}}),
         scene::Series({1, 2, scene::Kind::depth, {2}}, {})});
    std::vector<scene::Query> queries(n, scene::Query{0, 10, 0});
    bench::measure(state, n * 2, [&] {
        const auto out = spatial(rig, queries);
        return out.size() == 2 * n && out[2 * n - 2].state == Availability::ready &&
               out.back().state == Availability::missing;
    });
}

BENCHMARK(MatchSensors)->Arg(16384)->Arg(262144);
} // namespace
} // namespace didpix::apps::inference
