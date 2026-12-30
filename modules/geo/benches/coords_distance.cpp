#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void Measure3DOffsets(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point3> p(n, {1, -1, 10});
    bench::measure(state, n, [&] {
        double total = 0;
        for (auto q : p) {
            total += distance(Point3{-1, 2, 4}, q);
        }
        return total == 7. * n;
    });
}

BENCHMARK(Measure3DOffsets)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
