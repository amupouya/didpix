#include "check.hpp"
#include <didpix/geo/obb.hpp>

namespace didpix::geo {
namespace {
void OrientedEnvelopes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<OBB> boxes(n, {5, 3, 6, 2, 0});
    std::vector<XYXY> out(n);
    bench::measure(state, n, [&] {
        bounds(boxes, out);
        return out.back() == XYXY{2, 2, 8, 4};
    });
}

BENCHMARK(OrientedEnvelopes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
