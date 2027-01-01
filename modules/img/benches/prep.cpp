#include "check.hpp"
#include <didpix/img/pack.hpp>
#include <array>
#include <numeric>

namespace didpix::img {
namespace {

// Compare the complete packing operation with all buffers preallocated.
// Native RGB bytes are mapped to signed BGR codes by subtracting 128.
// Each scale is a power of two, so all reference codes are exact.
template <bool direct, Axes axes>
void PackInt8(benchmark::State &state) {
    constexpr size_t h = 320, w = 512, plane = h * w;
    const auto count = static_cast<size_t>(state.range(0));
    const auto size = count * plane * 3;
    std::vector<std::uint8_t> rgb(size);
    std::iota(rgb.begin(), rgb.end(), 0);
    std::vector<View> frames;
    for (size_t i = 0; i < count; ++i) {
        const auto frame = std::span(rgb).subspan(i * plane * 3, plane * 3);
        frames.emplace_back(
            tensor::View(std::as_bytes(frame), DType::u8, tensor::Layout({h, w, 3})), Format::rgb);
    }
    const auto shape =
        axes == Axes::chw ? tensor::Shape{count, 3, h, w} : tensor::Shape{count, h, w, 3};
    std::vector<std::int8_t> codes(size);
    const tensor::Writable dest(std::as_writable_bytes(std::span(codes)), DType::i8,
                                tensor::Layout(shape));
    const Channel order[]{{2, .5f, -64}, {1, .25f, -32}, {0, 1, -128}};
    const double scales[]{.5, .25, 1};
    const tensor::Quant quant{scales, {}, axes == Axes::chw ? 1 : 3};
    if constexpr (direct) {
        const ImageAt get = [&](size_t i) { return frames[i]; };
        bench::measure(state, size, [&] {
            pack_batch(dest, Format::rgb, axes, order, get, quant);
            return codes.front() == -126;
        });
    } else {
        tensor::Tensor packed(DType::f32, shape, 4 * size);
        const auto output = packed.write();
        const auto input = packed.read();
        bench::measure(state, size, [&] {
            prepare(frames, output, axes, order);
            tensor::quantize(input, dest, quant);
            return codes.front() == -126;
        });
    }
    for (size_t i = 0; i < size; ++i) {
        const auto pixel = axes == Axes::chw ? (i / (plane * 3)) * plane + i % plane : i / 3;
        const auto c = axes == Axes::chw ? i / plane % 3 : i % 3;
        if (codes[i] != int(rgb[pixel * 3 + 2 - c]) - 128) {
            state.SkipWithError("Wrong BGR image code");
            return;
        }
    }
}

void PlanarFloat(benchmark::State &state) {
    constexpr size_t n = 8, h = 416;
    const size_t w = state.range(0), plane = w * h;
    std::vector<uint8_t> input(3 * n * plane);
    std::iota(input.begin(), input.end(), 0);
    std::vector<float> output(input.size());
    std::vector<View> frames;
    for (size_t i = 0; i < n; ++i) {
        auto data = std::span(input).subspan(i * 3 * plane, 3 * plane);
        frames.emplace_back(tensor::View(std::as_bytes(data), DType::u8, tensor::Layout({h, w, 3})),
                            Format::bgr);
    }
    const tensor::Writable dst(std::as_writable_bytes(std::span(output)), DType::f32,
                               tensor::Layout({n, 3, h, w}));
    const Channel order[]{{2, 1.f / 255}, {1, 1.f / 255}, {0, 1.f / 255}};
    bench::measure(state, n, [&] {
        prepare(frames, dst, Axes::chw, order);
        return output.front() == 2 * (1.f / 255);
    });
    for (size_t i = 0; i < output.size(); ++i) {
        const size_t pixel = i / (3 * plane) * plane + i % plane;
        if (output[i] != input[3 * pixel + 2 - i / plane % 3] * (1.f / 255)) {
            state.SkipWithError("Incorrect planar channel or scale");
            return;
        }
    }
}

BENCHMARK(PlanarFloat)->Arg(416)->Arg(641);

BENCHMARK_TEMPLATE(PackInt8, false, Axes::hwc)->Arg(1)->Arg(8);
BENCHMARK_TEMPLATE(PackInt8, true, Axes::hwc)->Arg(1)->Arg(8);
BENCHMARK_TEMPLATE(PackInt8, false, Axes::chw)->Arg(1)->Arg(8);
BENCHMARK_TEMPLATE(PackInt8, true, Axes::chw)->Arg(1)->Arg(8);

} // namespace
} // namespace didpix::img
