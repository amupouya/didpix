#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void CloudExtrema(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    bench::measure(state, n, [&] {
        auto r = extrema(p);
        return r && r->x == AxisExtrema{0, double(n - 1), 0, n - 1};
    });
}

BENCHMARK(CloudExtrema)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
