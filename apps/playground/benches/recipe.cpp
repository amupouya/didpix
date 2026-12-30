#include "check.hpp"
#include <didpix/apps/playground/recipe.hpp>

namespace didpix::apps::playground {
namespace {
void MoveLastStage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Step> steps;
    for (unsigned i = 1; i <= n; ++i) {
        steps.push_back({i, Effect{pipe::Blur{3}}});
    }
    Recipe r({1, 1}, std::move(steps), n);
    bench::measure(state, n, [&] {
        auto changed = r.move(n, 0);
        return changed.index(n) == 0 && changed.version().revision == 2;
    });
}

BENCHMARK(MoveLastStage)->Arg(128)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
