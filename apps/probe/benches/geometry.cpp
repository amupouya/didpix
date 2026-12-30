#include "check.hpp"
#include <didpix/apps/probe/geometry.hpp>

namespace didpix::apps::probe {
namespace {
void RenderLetterbox(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(6 * n * n, std::byte{87});
    img::View src({bytes, tensor::DType::u8, tensor::Layout({n, n * 2, 3})}, img::Format::rgb);
    bench::measure(state, n * n, [&] {
        auto out = render(src, {n, n}, Mode::letterbox);
        return out.read().flat()[3 * n * n / 2] == std::byte{87} &&
               out.read().flat().size() == 3 * n * n;
    });
}

BENCHMARK(RenderLetterbox)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::probe
