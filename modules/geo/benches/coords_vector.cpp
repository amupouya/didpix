#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void DisplacementNorms(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Vec3> v(n, {2, 3, 6});
    bench::measure(state, n, [&] {
        double sum = 0;
        for (auto x : v) {
            sum += norm(x);
        }
        return sum == 7. * n;
    });
}

BENCHMARK(DisplacementNorms)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
