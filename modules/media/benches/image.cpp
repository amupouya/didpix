#include "check.hpp"
#include <didpix/media/image.hpp>
#include "png.hpp"

namespace didpix::media {
namespace {
void DecodePng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Png png(n);
    auto source = png.reader(state.range(1));
    bench::measure(state, n * n, [&] {
        auto image = decode_image(source);
        return image.info.width == n && image.info.height == n;
    });
}

BENCHMARK(DecodePng)->ArgsProduct({{32, 512}, {0, 1}});
} // namespace
} // namespace didpix::media
