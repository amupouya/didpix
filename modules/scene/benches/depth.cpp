#include "check.hpp"
#include <didpix/scene/depth.hpp>

namespace didpix::scene {
namespace {
void DecodeDepthMeters(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint16_t> mm(n * n, 2000);
    Depth a{{1, 2, 3},
            {std::as_bytes(std::span(mm)), tensor::DType::u16, tensor::Layout({n, n})},
            Metric{.001}};
    std::vector<Reading> out(n * n);
    bench::measure(state, n * n, [&] {
        read_depth(a, mask::rect(0, 0, n, n), out);
        return out.back().meters == 2 && out.front().valid;
    });
}

BENCHMARK(DecodeDepthMeters)->Arg(256)->Arg(1024);

void BackProjectDepth(benchmark::State &state) {
    const auto width = static_cast<unsigned>(state.range(0));
    const auto height = width * 3 / 4;
    const auto n = width * height;
    std::vector<std::uint16_t> mm(n, 2000);
    Depth d{{},
            {std::as_bytes(std::span(mm)), tensor::DType::u16, tensor::Layout({height, width})},
            Metric{.001}};
    const Optics camera{geo::Camera(525, 525, 0, 0), {width, height}};
    const DepthRays rays(camera, n);
    const auto w = mask::rect(0, 0, width, height);
    std::vector<double> xyz(3 * n);
    std::vector<std::uint8_t> valid(n);
    const bool prepared = state.range(1);
    bench::measure(state, n, [&] {
        if (prepared) {
            rays.unproject(d, w, {xyz, valid});
        } else {
            unproject_into(d, w, camera, {xyz, valid});
        }
        return xyz.front() == 0 && valid.front() == 1 && xyz.back() == 2;
    });
}

BENCHMARK(BackProjectDepth)->Args({640, 0})->Args({640, 1})->Args({1280, 0})->Args({1280, 1});
} // namespace
} // namespace didpix::scene
