#include "check.hpp"
#include <didpix/tensor/cast.hpp>
#include <array>
#include <numeric>

namespace didpix::tensor {
namespace {

void image(benchmark::State &state, std::size_t rows, std::size_t width, std::ptrdiff_t padding) {
    const auto row = width * 3;
    const auto pitch = static_cast<std::ptrdiff_t>(row) + padding;
    std::vector<std::uint8_t> bytes(rows * pitch);
    std::iota(bytes.begin(), bytes.end(), 0);
    std::vector<float> values(rows * row);
    const View src(std::as_bytes(std::span(bytes)), DType::u8,
                   Layout({rows, width, 3}, {pitch, 3, 1}));
    const Writable dst(std::as_writable_bytes(std::span(values)), DType::f32,
                       Layout({rows, width, 3}));
    bench::measure(state, values.size(), [&] {
        cast(src, dst);
        return values.back() == bytes[(rows - 1) * pitch + row - 1];
    });
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] != bytes[i / row * pitch + i % row]) {
            state.SkipWithError("Wrong floating-point value in HWC cast");
            return;
        }
    }
}

void CastHWC(benchmark::State &state) {
    image(state, 320, 512, state.range(0));
}

void CastFrame(benchmark::State &state) {
    image(state, state.range(0), state.range(1), state.range(2));
}

// IEEE encodings for 1, -2, 0.5 and 0, independent of the library converters.
template <DType type>
void Encode16(benchmark::State &state) {
    constexpr std::array<float, 4> pattern{1, -2, .5f, 0};
    constexpr std::array<std::uint16_t, 4> fp16{0x3c00, 0xc000, 0x3800, 0};
    constexpr std::array<std::uint16_t, 4> bf16{0x3f80, 0xc000, 0x3f00, 0};
    const auto &expected = type == DType::f16 ? fp16 : bf16;
    const auto n = static_cast<std::size_t>(state.range(0));
    std::vector<float> values(n);
    std::vector<std::uint16_t> codes(n);
    for (std::size_t i = 0; i < n; ++i) {
        values[i] = pattern[i % 4];
    }
    const View src(std::as_bytes(std::span(values)), DType::f32, Layout({n}));
    const Writable dst(std::as_writable_bytes(std::span(codes)), type, Layout({n}));
    bench::measure(state, n, [&] {
        cast(src, dst);
        return codes[n - 2] == expected[2];
    });
    for (std::size_t i = 0; i < n; ++i) {
        if (codes[i] != expected[i % 4]) {
            state.SkipWithError("Unexpected 16-bit encoding");
            return;
        }
    }
}

BENCHMARK(CastHWC)->Arg(0)->Arg(64);
BENCHMARK(CastFrame)
    ->Args({1080, 1920, 0})
    ->Args({2160, 3840, 0})
    ->Args({2160, 3840, 64})
    ->UseRealTime();
BENCHMARK_TEMPLATE(Encode16, DType::f16)->Arg(1024)->Arg(65536)->Arg(4194304);
BENCHMARK_TEMPLATE(Encode16, DType::bf16)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::tensor
