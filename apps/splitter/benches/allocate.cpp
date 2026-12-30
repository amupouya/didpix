#include "check.hpp"
#include <didpix/apps/splitter/allocate.hpp>

namespace didpix::apps::splitter {
namespace {
void AllocateEqualPartitions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Assignment> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{8, i}, 1}});
    }
    data::Partition parts[] = {{7}, {9}};
    Weight shares[] = {{7, 1}, {9, 1}};
    Request request{rows, shares, {parts}};
    bench::measure(state, n, [&] {
        auto out = allocate(request, {.seed = 42});
        return out.status == Status::matched && out.check.report().counts[0].assigned == n / 2;
    });
}

BENCHMARK(AllocateEqualPartitions)->Arg(2048)->Arg(32768);
} // namespace
} // namespace didpix::apps::splitter
