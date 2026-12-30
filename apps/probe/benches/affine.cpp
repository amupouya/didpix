#include "check.hpp"
#include <didpix/apps/probe/affine.hpp>

namespace didpix::apps::probe {
namespace {
void EstimateChannelScaling(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint8_t> pixels(3 * n);
    std::vector<float> values(3 * n);
    for (unsigned i = 0; i < n; ++i) {
        pixels[i * 3] = i % 251;
        pixels[i * 3 + 1] = i % 101;
        pixels[i * 3 + 2] = i % 47;
        for (unsigned c = 0; c < 3; ++c) {
            values[i * 3 + c] = 2.f * pixels[i * 3 + 2 - c] + 3;
        }
    }
    img::View rgb(
        {std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({n / 256, 256, 3})},
        img::Format::rgb);
    tensor::View v(std::as_bytes(std::span(values)), tensor::DType::f32,
                   tensor::Layout({n / 256, 256, 3}));
    bench::measure(state, n, [&] {
        auto fits = fit(rgb, v, {0, 0, 256, n / 256});
        return fits.size() == 6 && fits.front().order == std::array{2, 1, 0} &&
               fits.front().error < 1e-6;
    });
}

BENCHMARK(EstimateChannelScaling)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::probe
