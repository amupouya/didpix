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
} // namespace
} // namespace didpix::scene
