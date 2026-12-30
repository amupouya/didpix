#include "check.hpp"
#include <didpix/img/morph.hpp>

namespace didpix::img {
namespace {
void DilateRamp(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor input(DType::u8, {n, n}, pixels);
    auto data = input.write().flat();
    for (size_t i = 0; i < pixels; ++i) {
        data[i] = std::byte(i % 256);
    }
    View src(input.read(), Format::gray);
    tensor::Tensor output(DType::u8, {n, n}, pixels);
    Writable dst(output.write(), Format::gray);
    bench::measure(state, pixels, [&] {
        morph(src, dst, Morph::dilate, 3, 3, Element::cross);
        return dst.row(n / 2)[100] == std::byte{101};
    });
}

BENCHMARK(DilateRamp)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
