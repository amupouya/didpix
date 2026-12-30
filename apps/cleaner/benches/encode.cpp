#include "check.hpp"
#include <didpix/apps/cleaner/encode.hpp>

namespace didpix::apps::cleaner {
namespace {
void EncodeLosslessFrames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    media::Image image{{n, n, img::Format::gray, img::DType::u8}, {img::DType::u8, {n, n}, n * n}};
    auto pixels = image.pixels.write().flat();
    for (unsigned i = 0; i < n * n; ++i) {
        pixels[i] = std::byte(i % 256);
    }
    auto view = image.view();
    bench::measure(state, n * n, [&] {
        auto bytes = encode(view);
        return bytes.size() > 8 && bytes[0] == std::byte{137} && bytes[1] == std::byte{80};
    });
}

BENCHMARK(EncodeLosslessFrames)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::cleaner
