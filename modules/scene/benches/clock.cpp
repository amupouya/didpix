#include "check.hpp"
#include <didpix/scene/clock.hpp>

namespace didpix::scene {
namespace {
void StampVideoTicks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Time> ticks(n), out(n);
    for (unsigned i = 0; i < n; ++i) {
        ticks[i] = i;
    }
    Clock clock(1, 1000, 30);
    bench::measure(state, n, [&] {
        clock.stamp(ticks, out);
        return out.back() == Time(n - 1) * 1000000 + 30;
    });
}

BENCHMARK(StampVideoTicks)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
