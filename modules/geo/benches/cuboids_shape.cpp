#include "check.hpp"
#include <didpix/geo/cuboids.hpp>

namespace didpix::geo {
namespace {
void Volume3D(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Cuboid> boxes(n, {{1, 2, 3}, {4, 6, 8}});
    bench::measure(state, n, [&] {
        double sum = 0;
        for (auto &box : boxes) {
            sum += volume(box);
        }
        return sum == 192. * n;
    });
}

BENCHMARK(Volume3D)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
