#include "check.hpp"
#include <didpix/geo/paths.hpp>

namespace didpix::geo {
namespace {
void SimplifyPath(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    std::vector<size_t> indices(n);
    std::vector<uint8_t> keep(n);
    std::vector<PathRange> pending(n);
    bench::measure(state, n, [&] {
        return simplify(p, .25, indices, {keep, pending}) == 2 && indices[1] == n - 1;
    });
}

BENCHMARK(SimplifyPath)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
