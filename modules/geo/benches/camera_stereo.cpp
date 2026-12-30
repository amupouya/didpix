#include "check.hpp"
#include <didpix/geo/camera.hpp>

namespace didpix::geo {
namespace {
void DepthMillimeters(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<double> mm(n, 4000);
    for (unsigned i = 0; i < n; i += 4) {
        mm[i] = 0;
    }
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (auto v : mm) {
            hits += metric_depth(v, .001) == 4;
        }
        return hits == n * 3 / 4;
    });
}

BENCHMARK(DepthMillimeters)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
