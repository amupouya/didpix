#include "check.hpp"
#include <didpix/ann/policy.hpp>

namespace didpix::ann {
namespace {
void ReplayVisibilityCutoff(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Schema schema(1, {{2, "car"}});
    Policy policy(7, schema, {{2, Action::drop, .5}});
    std::vector<Measurement> batch;
    for (unsigned i = 0; i < n; ++i) {
        batch.push_back({i + 1, 2, i % 2 ? .5 : .25});
    }
    bench::measure(state, n, [&] {
        auto out = policy.evaluate(1, batch, n);
        return out.size() == n && out.front().action == Action::drop &&
               out.back().action == Action::keep;
    });
}

BENCHMARK(ReplayVisibilityCutoff)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
