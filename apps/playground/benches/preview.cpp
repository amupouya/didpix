#include "check.hpp"
#include <didpix/apps/playground/preview.hpp>

namespace didpix::apps::playground {
namespace {
void RenderLocalBlur(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 256);
    }
    img::View image({bytes, img::DType::u8, tensor::Layout({n, n})}, img::Format::gray);
    Original o{{{1, 2}, 5}, image};
    Recipe r({1, 1}, {{4, Effect{pipe::Blur{3}}}});
    bench::measure(state, n * n / 4, [&] {
        Preview p(r, o, {2, 2, n / 2, n / 2});
        return p.region().support == pipe::Rect{1, 1, n / 2 + 2, n / 2 + 2} &&
               img::View(p.view(), img::Format::gray).row(1)[0] == std::byte{2};
    });
}

BENCHMARK(RenderLocalBlur)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
