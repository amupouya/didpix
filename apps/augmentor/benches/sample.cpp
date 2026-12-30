#include "check.hpp"
#include <didpix/apps/augmentor/sample.hpp>

namespace didpix::apps::augmentor {
namespace {
void SampleStages(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stage> stages;
    for (unsigned i = 0; i < n; ++i) {
        stages.push_back({i + 1, {{Uniform{Parameter::saturation, .1, 2}}}});
    }
    Recipe recipe({3, 5}, std::move(stages));
    uint64_t variation = 0;
    bench::measure(state, n, [&] {
        Sample sample(recipe, {{{1, 1}, 5}, 128, 128, img::Format::rgb}, {7, variation++});
        return sample.record().choices().size() == n;
    });
}

BENCHMARK(SampleStages)->Arg(4)->Arg(64);
} // namespace
} // namespace didpix::apps::augmentor
