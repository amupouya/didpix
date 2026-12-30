#include "check.hpp"
#include <didpix/img/edge.hpp>

namespace didpix::img {
namespace {
void SobelRamp(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor input(DType::u8, {n, n}, pixels);
    auto data = input.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        data[i] = std::byte(i % 256);
    }
    View src(input.read(), Format::gray);
    std::vector<float> out(pixels);
    Writable dst({std::as_writable_bytes(std::span(out)), DType::f32, tensor::Layout({n, n})},
                 Format::gray);
    bench::measure(state, pixels, [&] {
        derivative(src, dst, Derivative::sobel_x);
        return out[n + 1] == 8;
    });
}

BENCHMARK(SobelRamp)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
