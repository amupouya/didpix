#include "check.hpp"
#include <didpix/apps/debugger/timeline.hpp>

namespace didpix::apps::debugger {
namespace {
void ResolveTraceRoute(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Capture c(Session({}, {{5, {{1, 2}, 1}}}));
    c.record({1, {}, 0, {{{}, 5}}});
    for (unsigned i = 2; i <= n; ++i) {
        c.record({i, {}, 0, {{i - 1, 0}}});
    }
    Timeline t(std::move(c));
    bench::measure(state, n, [&] {
        auto r = t.route({n, 0});
        return r.rows.size() == n && r.rows.back() == n - 1;
    });
}

BENCHMARK(ResolveTraceRoute)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::debugger
