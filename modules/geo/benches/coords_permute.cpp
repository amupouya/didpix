#include "check.hpp"
#include <didpix/geo/coords.hpp>

namespace didpix::geo {
namespace {
void ReverseLandmarks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Point2> p(n);
    for (unsigned i = 0; i < n; ++i) {
        p[i] = {double(i), 0};
    }
    std::vector<size_t> order;
    for (unsigned i = 0; i < n; ++i) {
        order.push_back(n - i - 1);
    }
    std::vector<Point2> out(n);
    std::vector<uint8_t> flags(n);
    bench::measure(state, n, [&] {
        permute(p, order, out, flags);
        return out.front() == p.back() && out.back() == p.front();
    });
}

BENCHMARK(ReverseLandmarks)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
