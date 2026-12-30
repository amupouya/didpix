#include "check.hpp"
#include <didpix/apps/inference/overlay.hpp>
#include "../tests/fixture.hpp"
#include <numeric>

namespace didpix::apps::inference {
namespace {
void BoxOverlays(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::vector<predict::Region> rows(n, test::region());
    std::vector<size_t> indices(n);
    std::iota(indices.begin(), indices.end(), size_t{0});
    bench::measure(state, n, [&] {
        const auto out = overlay({5, 3, 7}, rows, indices);
        return out.vertices.size() == 4 * n && out.marks.size() == n && out.contours.size() == n &&
               out.vertices[4 * n - 2] == Vertex{6, 6} && out.marks.back().index == n - 1;
    });
}

BENCHMARK(BoxOverlays)->Arg(4096)->Arg(131072);
} // namespace
} // namespace didpix::apps::inference
