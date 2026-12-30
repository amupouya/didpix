#include "check.hpp"
#include <didpix/io/range.hpp>

namespace didpix::io {
namespace {
void Subwindows(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    constexpr uint64_t base = 1ull << 35;
    Range range(base, 8ull * n);
    bench::measure(state, n, [&] {
        uint64_t total = 0;
        for (size_t i = 0; i < n; ++i) {
            total += range.sub(8 * i, 8).end() - base;
        }
        return total == 4ull * n * (n + 1);
    });
}

BENCHMARK(Subwindows)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::io
