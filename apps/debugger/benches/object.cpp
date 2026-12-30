#include "check.hpp"
#include <didpix/apps/debugger/object.hpp>

namespace didpix::apps::debugger {
namespace {
void TraceObjectChanges(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    pipe::Element id{{3, 1}, 7};
    Capture c(Session({}, {{5, {{9, 3}, 1}}}));
    c.record({1, {}, 0, {{{}, 5}}, {}, {{id, pipe::Change::unchanged}}});
    for (unsigned i = 2; i <= n; ++i) {
        c.record({i, {}, 0, {{i - 1, 0}}, {}, {{id, pipe::Change::moved}}});
    }
    Timeline t(std::move(c));
    bench::measure(state, n, [&] {
        auto r = history(t, id);
        return r.observations.size() == n && r.observations[1].first &&
               !r.observations.back().first;
    });
}

BENCHMARK(TraceObjectChanges)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::debugger
