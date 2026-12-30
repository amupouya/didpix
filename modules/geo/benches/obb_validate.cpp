#include "check.hpp"
#include <didpix/geo/obb.hpp>

namespace didpix::geo {
namespace {
void CheckOrientedBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<OBB> boxes(n, {5, 3, 6, 2, 0});
    std::vector<BoxIssue> out(n);
    bench::measure(state, n, [&] {
        validate(boxes, out);
        return out.back() == BoxIssue::none;
    });
}

BENCHMARK(CheckOrientedBoxes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
