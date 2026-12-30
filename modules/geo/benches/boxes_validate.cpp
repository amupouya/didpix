#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void CheckDetections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    boxes.back() = {1, 0, 0, 1};
    std::vector<BoxCheck> out(n);
    bench::measure(state, n, [&] {
        validate(boxes, out);
        return out.front().issue == BoxIssue::none && out.back().issue != BoxIssue::none;
    });
}

BENCHMARK(CheckDetections)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
