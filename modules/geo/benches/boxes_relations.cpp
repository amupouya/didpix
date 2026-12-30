#include "check.hpp"
#include <didpix/geo/boxes.hpp>

namespace didpix::geo {
namespace {
void FilterCenters(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<XYXY> boxes(n, {0, 0, 8, 4});
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (unsigned i = 0; i < n; ++i) {
            hits += contains(boxes[i], i % 16, 2);
        }
        return hits == n / 2;
    });
}

BENCHMARK(FilterCenters)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::geo
