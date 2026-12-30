#include "check.hpp"
#include <didpix/apps/annotator/boxes.hpp>

namespace didpix::apps::annotator {
namespace {
void DragBoxCorners(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto b = box({4, 6}, {1, 2});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (drag(b, {-1, 1}, {-1, 1}) != geo::XYXY{0, 2, 4, 7}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DragBoxCorners)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
