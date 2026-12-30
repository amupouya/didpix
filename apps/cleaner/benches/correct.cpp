#include "check.hpp"
#include <didpix/apps/cleaner/correct.hpp>

namespace didpix::apps::cleaner {
namespace {
void ReflectStoredPixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    media::Image image{{n, n, img::Format::gray, img::DType::u8}, {img::DType::u8, {n, n}, n * n}};
    auto pixels = image.pixels.write().flat();
    for (unsigned i = 0; i < n * n; ++i) {
        pixels[i] = std::byte(i % 256);
    }
    bool reflected = false;
    bench::measure(state, n * n, [&] {
        auto out = correct({9, 1}, std::move(image), {}, {2});
        image = std::move(out.image);
        reflected = !reflected;
        return image.view().row(0)[0] == (reflected ? std::byte{255} : std::byte{0});
    });
}

BENCHMARK(ReflectStoredPixels)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::cleaner
