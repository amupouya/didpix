#include "check.hpp"
#include <didpix/pipe/image.hpp>
#include <algorithm>
#include <numeric>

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

void ConvertImageBatch(benchmark::State &state) {
    const auto batch = static_cast<std::size_t>(state.range(0));
    const tensor::Layout layout({batch, 1080, 1920, 3});
    std::vector<std::uint8_t> input(layout.size());
    std::iota(input.begin(), input.end(), 0);
    std::vector<float> pixels(input.size());
    const tensor::View source(std::as_bytes(std::span(input)), tensor::DType::u8, layout);
    const tensor::Writable dest(std::as_writable_bytes(std::span(pixels)), tensor::DType::f32,
                                layout);
    const Conversion operation = Cast{};
    bench::measure(state, input.size(), [&] {
        return convert(source, dest, operation) == tensor::DType::f32 &&
               pixels.back() == input.back();
    });
    if (!std::equal(input.begin(), input.end(), pixels.begin())) {
        state.SkipWithError("Incorrect batched pixel conversion");
    }
}

BENCHMARK(ConvertImageBatch)->Arg(1)->Arg(4);
} // namespace
} // namespace didpix::pipe
