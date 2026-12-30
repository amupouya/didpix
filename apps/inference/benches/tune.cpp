#include "check.hpp"
#include <didpix/apps/inference/tune.hpp>

namespace didpix::apps::inference {
namespace {
void TuneDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Schema schema(4, {{7, "cat"}});
    predict::Recipe recipe{};
    recipe.channels = {{7, .25}};
    recipe.activation = predict::Activation::probability;
    predict::Profile profile{recipe, {schema, recipe.channels, recipe.activation}, {}};
    std::vector<predict::Region> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{1, 2}, 0, i, {7, i % 2 ? .9 : .3, 0}, {0, 0, 10, 10}});
    }
    bench::measure(state, n, [&] {
        auto decision = tune(profile, rows, {.confidence = .5});
        return decision.below.size() == n / 2 && decision.selection.kept.size() == 1;
    });
}

BENCHMARK(TuneDetections)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::apps::inference
