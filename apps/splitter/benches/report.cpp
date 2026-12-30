#include "check.hpp"
#include <didpix/apps/splitter/report.hpp>

namespace didpix::apps::splitter {
namespace {
void SummarizeAllocation(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{8, i}, 1}});
    }
    data::Partition parts[] = {{7}, {9}};
    Weight shares[] = {{7, 1}, {9, 1}};
    Request request{rows, shares, {parts}};
    auto plan = allocate(request, {.seed = 42});
    bench::measure(state, n, [&] {
        auto out = report(plan);
        return out.eligible == n && out.status == Status::matched && out.partitions[0].actual == .5;
    });
}

BENCHMARK(SummarizeAllocation)->Arg(2048)->Arg(32768);
} // namespace
} // namespace didpix::apps::splitter
