#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void NearestPathPoint(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    bench::measure(state, n, [&] {
        auto q = nearest_on_path(Point2{.5, 1}, p);
        return q && q->point == Point2{.5, 0};
    });
}

BENCHMARK(NearestPathPoint)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
