#include "check.hpp"
#include <didpix/apps/probe/target.hpp>

namespace didpix::apps::probe {
namespace {
void MakeCalibrationImage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n * n, [&] {
        auto a = target(Pattern::mixed, n, n);
        auto v = a.read();
        return v.flat()[2] == std::byte{32} && v.flat()[3 * (n - 1)] == std::byte{255};
    });
}

BENCHMARK(MakeCalibrationImage)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::probe
