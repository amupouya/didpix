#include "check.hpp"
#include <didpix/pipe/spatial.hpp>

namespace didpix::pipe {
namespace {
void SynchronizeSensorFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<scene::Sample> samples;
    std::vector<scene::Query> queries;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({i + 1, i});
        queries.push_back({0, i, 0});
    }
    scene::Rig rig({scene::Series({4, 1, scene::Kind::camera, {1}}, samples)});
    bench::measure(state, n, [&] {
        auto out = synchronize(rig, queries, {}, n);
        return out.size() == n && out.back().match.record &&
               out.back().match.record->sample.id == n;
    });
}

BENCHMARK(SynchronizeSensorFrames)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe
