#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void ProjectPoints(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    Segment2 edge{{0, 1}, {4, 1}};
    bench::measure(state, n, [&] {
        for (auto q : p) {
            if (project_line(edge, q).distance != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ProjectPoints)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
