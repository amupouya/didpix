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

BENCHMARK(MeasureExposure)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
