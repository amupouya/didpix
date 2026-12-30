#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/ops.hpp>

namespace didpix::mask {
namespace {
void TallyShiftedStripes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto a = fixture::stripe({2048, n}, 0, 1536);
    const auto b = fixture::stripe({2048, n}, 512, 2048);
    const Counts expected{512ULL * n, 1024ULL * n, 512ULL * n};
    bench::measure(state, n, [&] { return tally(a, b) == expected; });
}

BENCHMARK(TallyShiftedStripes)->Arg(4096)->Arg(131072)->Arg(524288);
} // namespace
} // namespace didpix::mask
