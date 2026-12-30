#include "check.hpp"
#include <didpix/img/warp.hpp>

namespace didpix::img {
namespace {
void ReflectFrame(benchmark::State &state) {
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
        auto map = orient(src, dst, 2);
        benchmark::DoNotOptimize(map);
        return dst.row(0)[0] == std::byte{255};
    });
}

BENCHMARK(ReflectFrame)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
