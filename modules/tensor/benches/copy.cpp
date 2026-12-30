#include "check.hpp"
#include <didpix/tensor/copy.hpp>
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
} // namespace
} // namespace didpix::tensor
