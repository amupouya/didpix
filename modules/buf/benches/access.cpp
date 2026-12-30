#include "check.hpp"
#include <didpix/buf/access.hpp>

namespace didpix::buf {
namespace {
void CheckDisjointRanges(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * 2);
    auto data = std::span(bytes);
    auto first = data.first(n);
    bench::measure(state, 2 * n, [&] {
        size_t hits = 0;
        benchmark::DoNotOptimize(data);
        for (size_t i = 0; i < n * 2; ++i) {
            hits += overlaps(first, data.subspan(i, 1));
        }
        return hits == n;
    });
}

BENCHMARK(CheckDisjointRanges)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::buf
