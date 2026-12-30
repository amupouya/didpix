#include "check.hpp"
#include <didpix/apps/playground/preset.hpp>

namespace didpix::apps::playground {
namespace {
void ReadBlurPreset(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Step> steps;
    for (unsigned i = 1; i <= n; ++i) {
        steps.push_back({i, Effect{pipe::Blur{3}}});
    }
    Recipe r({1, 1}, std::move(steps), n);
    auto text = save(r);
    bench::measure(state, n, [&] {
        auto parsed = load(text);
        return parsed.steps().size() == n && parsed.steps().back().id == n;
    });
}

BENCHMARK(ReadBlurPreset)->Arg(128)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
