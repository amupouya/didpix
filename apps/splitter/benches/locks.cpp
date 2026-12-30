#include "check.hpp"
#include <didpix/apps/splitter/locks.hpp>

namespace didpix::apps::splitter {
namespace {
void FreezeHoldoutAssignments(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{8, i}, 1}});
    }
    data::Partition parts[] = {{7}, {9}};
    for (unsigned i = 0; i < n; i += 2) {
        rows[i].previous = 7;
    }
    bench::measure(state, n, [&] {
        auto out = locks(rows, {}, nullptr, {parts});
        return out.rows.size() == n && out.rows.front().assigned == 7;
    });
}

BENCHMARK(FreezeHoldoutAssignments)->Arg(2048)->Arg(32768);
} // namespace
} // namespace didpix::apps::splitter
