#include "check.hpp"
#include <didpix/img/tone.hpp>

namespace didpix::img {
namespace {
void InvertLuma(benchmark::State &state) {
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
    const std::array<decltype(curve()), 1> lookup{curve(-1, 1)};
    bench::measure(state, pixels, [&] {
        tone(src, dst, lookup);
        return dst.row(n - 1)[20] == std::byte{235};
    });
}

BENCHMARK(InvertLuma)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
