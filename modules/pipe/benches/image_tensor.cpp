#include "check.hpp"
#include <didpix/pipe/image.hpp>

namespace didpix::pipe {
namespace {
void PackChannelPlanes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint8_t> rgb(n * n * 3, 3);
    img::View image{{std::as_bytes(std::span(rgb)), tensor::DType::u8, tensor::Layout({n, n, 3})},
                    img::Format::rgb};
    std::vector<float> out(n * n * 3);
    tensor::Writable dest{std::as_writable_bytes(std::span(out)), tensor::DType::f32,
                          tensor::Layout({3, n, n})};
    std::array inputs{image};
    bench::measure(state, n * n, [&] {
        pack(inputs, dest, {img::Axes::chw, {{2, 2, -1}, {1}, {0}}});
        return out.front() == 5 && out.back() == 3;
    });
}

BENCHMARK(PackChannelPlanes)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::pipe
