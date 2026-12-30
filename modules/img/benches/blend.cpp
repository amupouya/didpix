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

BENCHMARK(CompositeOpacity)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
