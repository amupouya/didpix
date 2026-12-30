#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/tiles.hpp>

namespace didpix::mask {
namespace {
void PartitionSquare(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto input = fixture::stripe({n, n}, 0, n);
    const auto side = n / 128;
    bench::measure(state, n * side, [&] {
        const auto t = partition(input, {128, 128}, {side * side, n * side});
        return t.size() == side * side && t.occupied({n - 1, n - 1});
    });
}

BENCHMARK(PartitionSquare)->Arg(1024)->Arg(4096)->Arg(8192);
} // namespace
} // namespace didpix::mask
