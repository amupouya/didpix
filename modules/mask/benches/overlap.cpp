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

void FragmentedMasks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    // Each third pixel belongs to a different phase. Equal phases match
    // exactly, different phases are disjoint, including across planes.
    const Shape shape{96, 12, 2};
    auto make = [&](unsigned phase) {
        std::vector<Run> runs;
        for (unsigned z = 0; z < shape.depth; ++z) {
            for (unsigned y = 0; y < shape.height; ++y) {
                for (unsigned x = phase; x < shape.width; x += 3) {
                    runs.push_back({z, y, x, x + 1});
                }
            }
        }
        return Runs(shape, std::move(runs));
    };
    std::vector<Runs> left, right;
    for (unsigned i = 0; i < n; ++i) {
        left.push_back(make(i % 3));
        right.push_back(make((i + 1) % 3));
    }
    std::vector<Overlap> out(n * n);
    bench::measure(state, out.size(), [&] {
        overlap_block(left, right, out);
        return out[0].intersection == 0 && out[n].intersection == 768;
    });
    for (unsigned i = 0; i < n; ++i) {
        for (unsigned j = 0; j < n; ++j) {
            if (out[i * n + j].iou != (i % 3 == (j + 1) % 3 ? 1. : 0.)) {
                state.SkipWithError("Wrong overlap between mask phases");
                return;
            }
        }
    }
}

BENCHMARK(FragmentedMasks)->Arg(16)->Arg(64);
} // namespace
} // namespace didpix::mask
