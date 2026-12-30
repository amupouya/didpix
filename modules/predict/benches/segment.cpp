#include "check.hpp"
#include <didpix/predict/segment.hpp>
#include <array>

namespace didpix::predict {
namespace {
void RestoreSparse(benchmark::State &state) {
    const auto side = static_cast<uint32_t>(state.range(0));
    const mask::Shape shape{side, side};
    const pipe::Path path({1, 1}, {side, side}, {});
    std::vector<mask::Run> runs;
    for (uint32_t y = 0; y < side; y += 8) {
        runs.push_back({0, y, 1, side - 1});
    }
    const mask::Runs input(shape, std::move(runs));
    const auto window = mask::rect(0, 0, side, side);
    bench::measure(state, uint64_t(side) * side, [&] {
        const auto result = restore_mask(input, path, window, side);
        return result == input;
    });
}

BENCHMARK(RestoreSparse)->Arg(512)->Arg(2048);

void ThresholdVolume(benchmark::State &state) {
    const auto depth = static_cast<uint32_t>(state.range(0));
    const mask::Shape shape{512, 512, depth};
    std::vector<float> values(size_t(512) * 512 * depth, -1);
    for (size_t i = 0; i < values.size(); i += 512) {
        values[i] = 0;
    }
    bench::measure(state, values.size(), [&] {
        const auto out = segment(values, shape, {Activation::sigmoid, .5});
        return out.spans().size() == 512 * depth &&
               out.spans().back() == mask::Run{depth - 1, 511, 0, 1};
    });
}

BENCHMARK(ThresholdVolume)->Arg(4)->Arg(32);
} // namespace
} // namespace didpix::predict
