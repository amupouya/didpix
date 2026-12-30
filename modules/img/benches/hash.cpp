#include "check.hpp"
#include <didpix/img/hash.hpp>

namespace didpix::img {
namespace {
void HashConstantFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const size_t pixels = size_t(n) * n;
    tensor::Tensor input(DType::u8, {n, n}, pixels);
    View src(input.read(), Format::gray);
    bench::measure(state, pixels, [&] { return dhash(src) == 0; });
}

BENCHMARK(HashConstantFrames)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::img
