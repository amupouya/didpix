#include "check.hpp"
#include <didpix/apps/augmentor/recipe.hpp>

namespace didpix::apps::augmentor {
namespace {
void ValidateDistributions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stage> stages;
    for (unsigned i = 1; i <= n; ++i) {
        stages.push_back({i, {{Crop{4, 5}, 2}, {Uniform{Parameter::sigma, 0, 2}, 1}}, .5});
    }
    bench::measure(state, n, [&] {
        Recipe r({1, 3}, stages);
        return r.stages().size() == n && r.stages().back().id == n;
    });
}

BENCHMARK(ValidateDistributions)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::augmentor
