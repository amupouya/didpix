#include "check.hpp"
#include <didpix/apps/augmentor/image.hpp>

namespace didpix::apps::augmentor {
namespace {
void ReflectPixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 256);
    }
    Original o{{{1, 5}, 2},
               img::View({bytes, img::DType::u8, tensor::Layout({n, n})}, img::Format::gray)};
    Recipe r({}, {{8, {{Warp{pipe::Reflect{true, false}, int(n), int(n)}}}}});
    auto src = o.source();
    Replay replay(Sample(r, src, {1}), src);
    Workspace w;
    bench::measure(state, n * n, [&] {
        auto image = w.render(replay, o);
        return image.pixels.row(0)[0] == std::byte{255} &&
               image.pixels.row(n - 1)[n - 1] == std::byte{0};
    });
}

BENCHMARK(ReflectPixels)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::augmentor
