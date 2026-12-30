#include "check.hpp"
#include <didpix/apps/playground/plan.hpp>

namespace didpix::apps::playground {
namespace {
void PlanFilterChain(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Step> steps;
    for (unsigned i = 1; i <= n; ++i) {
        steps.push_back({i, Effect{pipe::Blur{3}}});
    }
    Recipe r({1, 1}, std::move(steps), n);
    bench::measure(state, n, [&] {
        Plan p(r, {640, 480, img::Format::gray});
        return p.stages().size() == n && p.stages().back().halo == 1;
    });
}

BENCHMARK(PlanFilterChain)->Arg(128)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
