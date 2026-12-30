#include "check.hpp"
#include <didpix/apps/probe/spatial.hpp>
#include <cmath>

namespace didpix::apps::probe {
namespace {
void InferDepthUnits(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<double> raw(n), metres(n);
    for (unsigned i = 0; i < n; ++i) {
        metres[i] = i % 100;
        raw[i] = metres[i] * 1000;
    }
    bench::measure(state, n, [&] {
        auto r = depth_scale(raw, metres);
        return r && std::abs(*r - .001) < 1e-12;
    });
}

BENCHMARK(InferDepthUnits)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::probe
