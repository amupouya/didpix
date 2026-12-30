#include "check.hpp"
#include <didpix/apps/debugger/session.hpp>

namespace didpix::apps::debugger {
namespace {
void ResolveTraceSources(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Binding> inputs;
    for (unsigned i = 1; i <= n; ++i) {
        inputs.push_back({i, {{8, i}, 9}, 12});
    }
    Session s({{1, 7}, {2, 3}, 4}, std::move(inputs));
    bench::measure(state, n, [&] {
        for (unsigned i = 1; i <= n; ++i) {
            if (s.source({i, 9}) != data::Ref{{8, i}, 9}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveTraceSources)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::debugger
