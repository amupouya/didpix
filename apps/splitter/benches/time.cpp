#include "check.hpp"
#include <didpix/apps/splitter/time.hpp>

namespace didpix::apps::splitter {
namespace {
void PartitionTimeline(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{1, i}, 0}, {}, {}, false, false, data::Window{4 * i, 4 * i + 1}, 1});
    }
    data::Partition parts[] = {{7}, {9}};
    auto seed = locks(rows, {}, nullptr, {parts});
    bench::measure(state, n, [&] {
        auto t = timeline(seed, 1);
        return t.moments.size() == n && t.moments.back().block == n - 1;
    });
}

BENCHMARK(PartitionTimeline)->Arg(2048)->Arg(32768);
} // namespace
} // namespace didpix::apps::splitter
