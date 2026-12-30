#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void EdgeMembership(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    Segment2 edge{{0, 0}, {double(n / 2), 0}};
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (auto q : p) {
            hits += on_segment(edge, q);
        }
        return hits == n / 2 + 1;
    });
}

BENCHMARK(EdgeMembership)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
