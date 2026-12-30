#include "check.hpp"
#include <didpix/ann/shape.hpp>

namespace didpix::ann {
namespace {
void PickIndexedBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Attachment> boxes;
    for (unsigned i = 0; i < n; ++i) {
        double x = 2. * i;
        boxes.push_back({i + 1, {i, 1}, 2, {1}, geo::XYXY{x, 0, x + 1, 1}});
    }
    ShapeIndex index(boxes);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto hit = index.hit({2. * i + .5, .5}, 0, n, n);
            if (hit.size() != 1 || hit.front() != i) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(PickIndexedBoxes)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::ann
