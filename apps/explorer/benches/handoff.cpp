#include "check.hpp"
#include <didpix/apps/explorer/handoff.hpp>

namespace didpix::apps::explorer {
namespace {
void CollectSnapshot(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    data::Snapshot s({{1, 1}}, rows);
    bench::measure(state, n, [&] {
        auto r = collect(s, {}, {.rows = n});
        return r.examined == n && r.matches.items().size() == n;
    });
}

BENCHMARK(CollectSnapshot)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::explorer
