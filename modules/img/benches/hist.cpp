#include "check.hpp"
#include <didpix/img/hist.hpp>

namespace didpix::img {
namespace {
void GrayHistogram(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> pixels(n, std::byte{23});
    View v{{pixels, DType::u8, tensor::Layout({n / 32, 32})}, Format::gray};
    bench::measure(state, n, [&] { return histogram(v)[23] == n; });
}

BENCHMARK(GrayHistogram)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::img
