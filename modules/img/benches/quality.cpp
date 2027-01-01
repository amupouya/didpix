#include "check.hpp"
#include <didpix/img/quality.hpp>

namespace didpix::img {
namespace {
void MeasureExposure(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor input(DType::u8, {n, n}, pixels);
    auto data = input.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        data[i] = std::byte(i % 256);
    }
    View src(input.read(), Format::gray);
    bench::measure(state, pixels, [&] {
        auto e = exposure(src);
        return e.mean == 127.5;
    });
}

void LaplacianVariance(benchmark::State &state) {
    const auto h = static_cast<size_t>(state.range(0)), w = h * 16 / 9;
    tensor::Tensor input(DType::u8, {h, w}, h * w);
    auto bytes = input.write().flat();
    // Even checkerboards give equal numbers of +1020 and -1020 responses,
    // including at the reflected boundaries.
    for (size_t y = 0; y < h; ++y) {
        for (size_t x = 0; x < w; ++x) {
            bytes[y * w + x] = std::byte(((y + x) & 1) * 255);
        }
    }
    View src(input.read(), Format::gray);
    bench::measure(state, h * w, [&] { return sharpness(src) == 1020. * 1020.; });
}

BENCHMARK(LaplacianVariance)->Arg(2160)->Arg(4320);

BENCHMARK(MeasureExposure)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
