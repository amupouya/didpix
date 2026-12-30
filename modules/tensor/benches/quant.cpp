#include "check.hpp"
#include <didpix/tensor/quant.hpp>
#include <array>

namespace didpix::tensor {
namespace {

enum class Direction { encode, decode };

// Exact binary fractions isolate the channel index from rounding error.
// The three-channel pattern crosses the 16384-element block boundary.
template <Direction direction>
void LinearQuant(benchmark::State &state) {
    const bool per_axis = state.range(0) == 3;
    constexpr std::array<double, 3> scales{.25, .5, 2};
    constexpr std::array<std::int64_t, 3> zeros{1, -3, 4};
    constexpr std::array<float, 3> pattern{-2, 3, 8};
    constexpr std::array<std::int8_t, 3> global{-7, 13, 33}, channels{-7, 3, 8};
    const auto &expected = per_axis ? channels : global;
    const Quant params = per_axis ? Quant{scales, zeros, -1}
                                  : Quant{std::span(scales).first(1), std::span(zeros).first(1)};
    const auto rows = static_cast<std::size_t>(state.range(1));
    std::vector<float> values(rows * 3);
    std::vector<std::int8_t> codes(rows * 3);
    for (std::size_t i = 0; i < values.size(); ++i) {
        if constexpr (direction == Direction::encode) {
            values[i] = pattern[i % 3];
        } else {
            codes[i] = expected[i % 3];
        }
    }
    const Layout layout({rows, 3});
    const Writable real(std::as_writable_bytes(std::span(values)), DType::f32, layout);
    const Writable integer(std::as_writable_bytes(std::span(codes)), DType::i8, layout);
    const auto src = direction == Direction::encode ? real.read() : integer.read();
    bench::measure(state, values.size(), [&] {
        if constexpr (direction == Direction::encode) {
            quantize(src, integer, params);
            return codes.back() == expected.back();
        } else {
            dequantize(src, real, params);
            return values.back() == pattern.back();
        }
    });
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (codes[i] != expected[i % 3] || values[i] != pattern[i % 3]) {
            state.SkipWithError("Incorrect channel scale or zero point");
            return;
        }
    }
}

BENCHMARK_TEMPLATE(LinearQuant, Direction::encode)->ArgsProduct({{1, 3}, {1024, 163840, 1048576}});
BENCHMARK_TEMPLATE(LinearQuant, Direction::decode)->ArgsProduct({{1, 3}, {1024, 163840}});
} // namespace
} // namespace didpix::tensor
