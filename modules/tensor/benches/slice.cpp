#include "check.hpp"
#include <didpix/tensor/slice.hpp>
#include <array>

namespace didpix::tensor {
namespace {

void SteppedCrop(benchmark::State &state) {
    const Layout input({8, 320, 512, 3});
    bench::measure(state, 1, [&] {
        const auto result = slice(input, -2, {510, 10, -2});
        return result.origin() == 1530 && result.shape()[2] == 250 && result.strides()[2] == -6;
    });
}

void ChannelsFirst(benchmark::State &state) {
    const Layout input({8, 320, 512, 3});
    constexpr std::array<std::ptrdiff_t, 4> axes{0, 3, 1, 2};
    const Strides expected{491520, 1, 1536, 3};
    bench::measure(state, 1, [&] {
        const auto output = permute(input, axes);
        return output.strides() == expected;
    });
}

void BroadcastChannels(benchmark::State &state) {
    const Layout channels({3});
    const Strides expected{0, 0, 0, 1};
    bench::measure(state, 1, [&] {
        const auto result = broadcast(channels, {8, 320, 512, 3});
        return result.strides() == expected;
    });
}

void ReshapePadded(benchmark::State &state) {
    const Layout input({320, 512, 3}, {1600, 3, 1});
    const Strides expected{1600, 1};
    bench::measure(state, 1, [&] {
        const auto result = reshape(input, {320, 1536});
        return result.strides() == expected;
    });
}

BENCHMARK(SteppedCrop);
BENCHMARK(ChannelsFirst);
BENCHMARK(BroadcastChannels);
BENCHMARK(ReshapePadded);
} // namespace
} // namespace didpix::tensor
