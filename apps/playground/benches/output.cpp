#include "check.hpp"
#include <didpix/apps/playground/output.hpp>

namespace didpix::apps::playground {
namespace {
void RenderFromOriginal(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 256);
    }
    img::View image({bytes, img::DType::u8, tensor::Layout({n, n})}, img::Format::gray);
    Original o{{{1, 2}, 5}, image};
    Preview p(Recipe({5, 1}, {{4, Effect{pipe::Equalize{}}}}), o, {2, 0, 128, 128}, true);
    bench::measure(state, n * n, [&] {
        auto full = output(p, o);
        return full.spec().width == n && full.image().row(n - 1)[127] == std::byte{127};
    });
}

BENCHMARK(RenderFromOriginal)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
