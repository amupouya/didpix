#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void NearestLandmark(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    bench::measure(state, n, [&] {
        auto r = nearest(Point2{double(n / 2), 1}, p);
        return r && r->distance == 1 && r->index == n / 2;
    });
}

BENCHMARK(NearestLandmark)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
