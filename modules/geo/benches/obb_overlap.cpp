#include "check.hpp"
#include <didpix/geo/obb.hpp>

namespace didpix::geo {
namespace {
void RotatedIoU(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<OBB> boxes(n, {5, 3, 6, 2, 0});
    bench::measure(state, n, [&] {
        for (auto &box : boxes) {
            if (overlap(box, OBB{5, 3, 2, 6, 0}).iou != .2) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RotatedIoU)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::geo
