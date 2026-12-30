#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void PolylineLength(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    bench::measure(state, n, [&] { return length(p) == n - 1; });
}

BENCHMARK(PolylineLength)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
