#include "check.hpp"
#include <didpix/apps/debugger/filter.hpp>

namespace didpix::apps::debugger {
namespace {
void ClassifyVisibilityDrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    ann::Schema schema(1, {{2, "car"}});
    ann::Policy policy(4, schema, {{2, ann::Action::drop, .7}});
    Observation row{{3}, {{{9, 1}, 6}, pipe::Change::dropped, .6, 4}, true, false};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (diagnose(row, {6, 2}, 1, policy).finding != Finding::expected) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ClassifyVisibilityDrops)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::debugger
