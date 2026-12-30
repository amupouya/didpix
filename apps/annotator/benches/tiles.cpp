#include "check.hpp"
#include <didpix/apps/annotator/tiles.hpp>

namespace didpix::apps::annotator {
namespace {
void StreamVisibleTiles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor pixels(img::DType::u8, {n, n}, n * n);
    img::View view(pixels.read(), img::Format::gray);
    auto bytes = media::encode_tiff({&view, 1}, 128);
    media::Tiff source{io::Reader(bytes)};
    bench::measure(state, n * n, [&] {
        size_t area = 0;
        auto count =
            stream(source, 0, {0, 0, n, n}, n * n, 1u << 24,
                   [&](media::Rect, img::View image) { area += image.rows() * image.cols(); });
        return area == n * n && count == (n / 128) * (n / 128);
    });
}

BENCHMARK(StreamVisibleTiles)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::annotator
