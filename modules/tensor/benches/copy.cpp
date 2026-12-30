#include "check.hpp"
#include <didpix/tensor/copy.hpp>
#include <cstring>
#include <algorithm>
#include <numeric>

namespace didpix::tensor {
namespace {

void CopyHWC(benchmark::State &state) {
    const std::ptrdiff_t pitch = 1536 + state.range(0);
    std::vector<std::uint8_t> src(320 * pitch), dst(320 * 1536);
    std::iota(src.begin(), src.end(), 0);
    const View input(std::as_bytes(std::span(src)), DType::u8,
                     Layout({320, 512, 3}, {pitch, 3, 1}));
    const Writable output(std::as_writable_bytes(std::span(dst)), DType::u8, Layout({320, 512, 3}));
    bench::measure(state, dst.size(), [&] {
        copy(input, output);
        return dst.back() == src[319 * pitch + 1535];
    });
    for (std::size_t y = 0; y < 320; ++y) {
        if (!std::equal(dst.data() + y * 1536, dst.data() + (y + 1) * 1536,
                        src.data() + y * pitch)) {
            state.SkipWithError("Wrong row or padding in HWC copy");
            return;
        }
    }
}

void PackReversed(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    std::vector<std::uint8_t> src(n);
    std::iota(src.begin(), src.end(), 0);
    const View input(std::as_bytes(std::span(src)), DType::u8, Layout({n}, {-1}, n - 1));
    bench::measure(state, n, [&] {
        const auto packed = pack(input, n);
        const auto result = packed.read().storage();
        return result.front() == std::byte{255} && result.back() == std::byte{0};
    });
}

BENCHMARK(CopyHWC)->Arg(0)->Arg(64);
BENCHMARK(PackReversed)->Arg(1024)->Arg(491520);

// Each 4K row has 64 bytes of alignment padding. The reference copies exactly
// the active bytes and has no tensor dispatch or shape handling.
template <bool reference>
void PackPitchedRGB(benchmark::State &state) {
    const auto rows = static_cast<size_t>(state.range(0));
    const auto cols = static_cast<size_t>(state.range(1));
    const auto width = cols * 3, pitch = width + 64;
    std::vector<std::byte> src(rows * pitch), dst(rows * width);
    for (size_t i = 0; i < src.size(); ++i) {
        src[i] = std::byte(i % 251);
    }
    const View a(src, DType::u8, Layout({rows, cols, 3}, {static_cast<ptrdiff_t>(pitch), 3, 1}));
    const Writable b(dst, DType::u8, Layout({rows, cols, 3}));
    bench::measure(state, dst.size(), [&] {
        if constexpr (reference) {
            for (size_t i = 0; i < rows; ++i) {
                std::memcpy(dst.data() + i * width, src.data() + i * pitch, width);
            }
            benchmark::ClobberMemory();
        } else {
            copy(a, b);
        }
        return dst.back() == src[src.size() - 65];
    });
    for (size_t i = 0; i < rows; ++i) {
        if (std::memcmp(src.data() + i * pitch, dst.data() + i * width, width) != 0) {
            state.SkipWithError("Wrong packed pixels");
            return;
        }
    }
}

BENCHMARK_TEMPLATE(PackPitchedRGB, false)->Args({1080, 1920})->Args({2160, 3840});
BENCHMARK_TEMPLATE(PackPitchedRGB, true)->Args({1080, 1920})->Args({2160, 3840});
} // namespace
} // namespace didpix::tensor
