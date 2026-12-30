#include "check.hpp"
#include <didpix/media/tiff.hpp>

namespace didpix::media {
namespace {
void ReadTiledPage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor plane(tensor::DType::u16, {n, n}, 2 * n * n);
    img::View view(plane.read(), img::Format::gray);
    std::array pages{view, view};
    auto data = encode_tiff(pages, 128, {}, true);
    Tiff file{io::Reader(data)};
    bench::measure(state, n * n, [&] {
        auto r = file.read(1, {0, 0, n, n}, 2 * n * n);
        return r.blocks == (n / 128) * (n / 128) && r.pixels.read().flat().size() == 2 * n * n;
    });
}

BENCHMARK(ReadTiledPage)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::media
