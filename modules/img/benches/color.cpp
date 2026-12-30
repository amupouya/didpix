#include "check.hpp"
#include <didpix/img/color.hpp>

namespace didpix::img {
namespace {
void GrayscaleRed(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor image(DType::u8, {n, n, 3}, pixels * 3);
    auto data = image.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        data[3 * i] = std::byte{255};
    }
    View src(image.read(), Format::rgb);
    tensor::Tensor mono(DType::u8, {n, n}, pixels);
    Writable dst(mono.write(), Format::gray);
    bench::measure(state, pixels, [&] {
        color(src, dst);
        return dst.row(n - 1)[n - 1] == std::byte{76};
    });
}

BENCHMARK(GrayscaleRed)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
