#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/overlap.hpp>

namespace didpix::mask {
namespace {
void PairwiseIntersection(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Runs> inputs;
    for (unsigned i = 0; i < n; ++i) {
        inputs.push_back(fixture::stripe({1024, 64}, i, i + 512));
    }
    std::vector<Overlap> out(n * n);
    bench::measure(state, n * n, [&] {
        overlap_block(inputs, inputs, out);
        return out.front().iou == 1 && out[n - 1].intersection == 64 * (513 - n);
    });
    for (unsigned i = 0; i < n; ++i) {
        for (unsigned j = 0; j < n; ++j) {
            const auto d = std::max(i, j) - std::min(i, j);
            if (out[i * n + j].iou != double(512 - d) / (512 + d)) {
                state.SkipWithError("Wrong pairwise IoU");
                return;
            }
        }
    }
}

BENCHMARK(PairwiseIntersection)->Arg(64)->Arg(256);
} // namespace
} // namespace didpix::mask
