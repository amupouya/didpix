#include "check.hpp"
#include <didpix/pipe/image.hpp>

namespace didpix::pipe {
namespace {
void CropImageWindow(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor image(tensor::DType::u8, {n, n}, n * n),
        out(tensor::DType::u8, {n / 2, n / 2}, n * n / 4);
    image.write().flat()[n + 1] = std::byte{93};
    img::View src(image.read(), img::Format::gray);
    img::Writable dst(out.write(), img::Format::gray);
    bench::measure(state, n * n / 4, [&] {
        (void)transform(src, dst, Crop{1, 1});
        return dst.row(0)[0] == std::byte{93};
    });
}

BENCHMARK(CropImageWindow)->Arg(1024)->Arg(4096);
} // namespace
} // namespace didpix::pipe
