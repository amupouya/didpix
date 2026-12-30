#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/regions.hpp>

namespace didpix::mask {
namespace {
void ExtractAcrossTiles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto side = n / 128;
    const TileBudget budget{side * side, n * side};
    const auto input = partition(fixture::stripe({n, n}, 0, n), {128, 128}, budget);
    const auto window = rect(1, 1, n - 1, n - 1);
    bench::measure(state, (n - 2) * side, [&] {
        const auto out = extract(input, window, budget);
        return out.spans().size() == n - 2 && out.spans().front() == Run{0, 0, 0, n - 2} &&
               out.spans().back() == Run{0, n - 3, 0, n - 2};
    });
}

BENCHMARK(ExtractAcrossTiles)->Arg(1024)->Arg(4096)->Arg(8192);
} // namespace
} // namespace didpix::mask
