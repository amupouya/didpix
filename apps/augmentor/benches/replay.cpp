#include "check.hpp"
#include <didpix/apps/augmentor/replay.hpp>

namespace didpix::apps::augmentor {
namespace {
void RebuildChosenCrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Source src{{{2, 3}, 4}, 90, 60, img::Format::gray};
    Recipe r({1, 1}, {{4, {{Crop{32, 24}}}}, {6, {{Uniform{Parameter::threshold, 30, 200}}}}});
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.emplace_back(r, src, Seed{i});
    }
    bench::measure(state, n, [&] {
        for (const auto &s : samples) {
            Replay a(s, src);
            if (a.output().width != 32 || a.output().height != 24 || a.steps().size() != 2) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RebuildChosenCrops)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::augmentor
