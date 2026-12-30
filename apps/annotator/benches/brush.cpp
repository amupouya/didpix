#include "check.hpp"
#include <didpix/apps/annotator/brush.hpp>

namespace didpix::apps::annotator {
namespace {
void RasterizeLongStroke(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    mask::Cell path[]{{n - 1, 2}, {0, 2}};
    bench::measure(state, n, [&] {
        auto ink = stroke({n, 4}, path, {0});
        return ink.spans().size() == 1 && ink.spans()[0] == mask::Run{0, 2, 0, n};
    });
}

BENCHMARK(RasterizeLongStroke)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::annotator
