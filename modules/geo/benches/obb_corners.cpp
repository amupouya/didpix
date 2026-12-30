#include "check.hpp"
#include <didpix/geo/obb.hpp>

namespace didpix::geo {
namespace {
void OrientedCorners(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<OBB> boxes(n, {5, 3, 6, 2, 0});
    bench::measure(state, n, [&] {
        for (auto &box : boxes) {
            if (corners(box)[0] != Point2{2, 2}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(OrientedCorners)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
