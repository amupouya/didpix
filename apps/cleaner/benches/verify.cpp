#include "check.hpp"
#include <didpix/apps/cleaner/verify.hpp>

namespace didpix::apps::cleaner {
namespace {
void VerifyStagedPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    media::Image image{{n, n, img::Format::gray, img::DType::u8}, {img::DType::u8, {n, n}, n * n}};
    auto pixels = image.pixels.write().flat();
    for (unsigned i = 0; i < n * n; ++i) {
        pixels[i] = std::byte(i % 256);
    }
    auto x = correct({5, 6}, std::move(image), {});
    auto bytes = encode(x.image.view());
    Readback actual{x.origin, bytes, x.labels};
    bench::measure(state, n * n, [&] { return verify(x, {}, bytes, actual).passed(); });
}

BENCHMARK(VerifyStagedPng)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::cleaner
