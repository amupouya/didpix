#include "check.hpp"
#include <didpix/predict/contract.hpp>
#include <array>
#include <algorithm>
#include <numeric>

namespace didpix::predict {
namespace {
void UnpackChannels(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> codes(2 * n, 4);
    tensor::View src(std::as_bytes(std::span(codes)), tensor::DType::u8, tensor::Layout({n, 2}));
    std::vector<float> output(codes.size());
    const std::array<double, 2> scales{.25, 2};
    bench::measure(state, 2 * n, [&] {
        unpack(src, output, tensor::Quant{scales, {}, 1});
        return output[0] == 1 && output[1] == 8 && output[2 * n - 2] == 1 && output.back() == 8;
    });
}

BENCHMARK(UnpackChannels)->Arg(262144)->Arg(4194304);

// Unscaled integer predictions take the cast route. The per-axis
// dequantization workload above does not exercise it.
void UnpackRaw(benchmark::State &state) {
    const auto rows = static_cast<std::size_t>(state.range(0));
    std::vector<std::uint8_t> codes(rows * 8);
    std::iota(codes.begin(), codes.end(), 0);
    const tensor::View src(std::as_bytes(std::span(codes)), tensor::DType::u8,
                           tensor::Layout({rows, 8}));
    std::vector<float> output(codes.size());
    bench::measure(state, codes.size(), [&] {
        unpack(src, output);
        return output.back() == codes.back();
    });
    if (!std::equal(codes.begin(), codes.end(), output.begin())) {
        state.SkipWithError("Incorrect unscaled predictions");
    }
}

BENCHMARK(UnpackRaw)->Arg(131072)->Arg(1048576);

void MapPorts(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::vector<model::Port> ports;
    std::vector<Meaning> specs;
    for (size_t i = 0; i < n; ++i) {
        auto name = "feature" + std::to_string(i);
        ports.push_back({name, tensor::DType::f32, std::vector<model::Dim>(2), "NC"});
        specs.push_back({name, "features", "NC"});
    }
    const model::Signature signature({}, std::move(ports));
    std::ranges::reverse(specs);
    bench::measure(state, n, [&] {
        const auto result = describe(signature, {}, specs);
        return result.outputs.size() == n && result.outputs.at("feature0") == "features";
    });
}

BENCHMARK(MapPorts)->Arg(256)->Arg(8192);
} // namespace
} // namespace didpix::predict
