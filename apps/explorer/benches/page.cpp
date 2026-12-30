#include "check.hpp"
#include <didpix/apps/explorer/page.hpp>

namespace didpix::apps::explorer {
namespace {
void ReadSnapshotPage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    data::Snapshot s({{1, 1}}, rows);
    bench::measure(state, n, [&] {
        auto p = page(s, {}, n, {}, {});
        return p.items.size() == n && p.at(n - 1).ref.key.id == n - 1;
    });
}

BENCHMARK(ReadSnapshotPage)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::explorer
