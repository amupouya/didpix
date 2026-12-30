#include "check.hpp"
#include <didpix/apps/doctor/spatial.hpp>
#include <limits>

namespace didpix::apps::doctor {
namespace {
void FindNonfinitePoints(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<geo::Point3> p(n);
    p.back().x = std::numeric_limits<double>::quiet_NaN();
    scene::Attributes attrs({1, 3, 7}, n);
    bench::measure(state, n, [&] {
        Report r({1, 1});
        points(r, {{1, 2}, 1}, attrs, p, {});
        return r.total() == 1 && r.findings()[0].where.detail == n - 1;
    });
}

BENCHMARK(FindNonfinitePoints)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::doctor
