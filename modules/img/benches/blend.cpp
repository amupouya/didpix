#include "check.hpp"
#include <didpix/img/blend.hpp>

namespace didpix::img {
namespace {
void CompositeOpacity(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor image(DType::u8, {n, n, 3}, pixels * 3);
    auto data = image.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        data[3 * i] = std::byte{255};
    }
    View src(image.read(), Format::rgb);
    tensor::Tensor fg(DType::u8, {n, n, 4}, pixels * 4), out(DType::u8, {n, n, 3}, pixels * 3);
    auto alpha = fg.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        alpha[4 * i + 3] = std::byte{128};
    }
    View top(fg.read(), Format::rgba);
    Writable dst(out.write(), Format::rgb);
    bench::measure(state, pixels, [&] {
        over(src, top, dst);
        return dst.row(0)[0] == std::byte{127};
    });
}

template <bool compressed>
void PaintMask(benchmark::State &state) {
    constexpr unsigned side = 1024;
    constexpr size_t pixels = side * side;
    tensor::Tensor input(DType::u8, {side, side}, pixels), output(DType::u8, {side, side}, pixels);
    const View src(input.read(), Format::gray);
    Writable dst(output.write(), Format::gray);
    std::vector<uint8_t> bits(pixels);
    for (unsigned y = 0; y < side; ++y) {
        for (unsigned x = 0; x < side; ++x) {
            bits[y * side + x] = state.range(0) == 0   ? (y % 128 == 0 && x < side / 2)
                                 : state.range(0) == 1 ? 1
                                                       : (x + y) % 2;
        }
    }
    const auto grid = mask::dense(bits, {side, side});
    auto run = [&](const auto &area) {
        paint(src, dst, area, {{200}});
        for (size_t i = 0; i < pixels; ++i) {
            if (dst.bytes()[i] != std::byte(bits[i] * 200)) {
                state.SkipWithError("Incorrect overlay");
                return;
            }
        }
        bench::measure(state, pixels, [&] {
            paint(src, dst, area, {{200}});
            return dst.bytes()[0] == std::byte(bits[0] * 200);
        });
    };
    if constexpr (compressed) {
        run(mask::encode(grid, pixels));
    } else {
        run(grid);
    }
}

// Sparse rows, solid foreground, then alternating single pixels.
BENCHMARK_TEMPLATE(PaintMask, false)->Arg(0)->Arg(1)->Arg(2);
BENCHMARK_TEMPLATE(PaintMask, true)->Arg(0)->Arg(1)->Arg(2);

BENCHMARK(CompositeOpacity)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
