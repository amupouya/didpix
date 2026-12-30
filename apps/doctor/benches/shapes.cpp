#include "check.hpp"
#include <didpix/apps/doctor/shapes.hpp>

namespace didpix::apps::doctor {
namespace {
void InspectDisjointBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Box> items;
    for (unsigned i = 0; i < n; ++i) {
        items.push_back({{2, {i + 1, 1}}, i + 1, 4, {double(i), 0, i + 1., 1}});
    }
    bench::measure(state, n, [&] {
        Report r({1, 1});
        boxes(r, {{1, 8}, 1}, items, {0, 0, double(n), 4});
        return r.total() == 0;
    });
}

BENCHMARK(InspectDisjointBoxes)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::doctor
