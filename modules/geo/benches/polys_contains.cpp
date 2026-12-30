#include "check.hpp"
#include <didpix/geo/polys.hpp>

namespace didpix::geo {
namespace {
void TestRegionWithHole(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Polys region{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {{{2, 2}, {6, 2}, {6, 4}, {2, 4}}}}};
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (unsigned i = 0; i < n; ++i) {
            hits += contains(region, i % 2 ? Point2{1, 1} : Point2{3, 3});
        }
        return hits == n / 2;
    });
}

BENCHMARK(TestRegionWithHole)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::geo
