#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void CheckLandmarks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    std::vector<PointStatus> out(n);
    bench::measure(state, n, [&] {
        validate(p, out);
        return out.back() == PointStatus::valid;
    });
}

BENCHMARK(CheckLandmarks)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
