#include "check.hpp"
#include <didpix/tensor/device.hpp>
#include <cstring>
#include <numeric>

namespace didpix::tensor {
namespace {

void HostTransfer(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    std::vector<std::uint32_t> input(n), output(n);
    std::iota(input.begin(), input.end(), 1u);
    const View src(std::as_bytes(std::span(input)), DType::u32, Layout({n}));
    const Writable dst(std::as_writable_bytes(std::span(output)), DType::u32, Layout({n}));
    bench::measure(state, n, [&] {
        const auto result = transfer(src, dst);
        return result.calls == 0 && result.bytes == n * 4 && output.back() == n;
    });
    if (input != output) {
        state.SkipWithError("Incorrect CPU transfer");
    }
}

// A CPU-backed region measures the cost of the chunking contract, not PCIe.
void ChunkedHostBackend(benchmark::State &state) {
    const auto cap = static_cast<std::size_t>(state.range(0));
    constexpr std::size_t n = 262145;
    std::vector<std::uint32_t> input(n), output(n);
    std::iota(input.begin(), input.end(), 1u);
    const View src(std::as_bytes(std::span(input)), DType::u32, Layout({n}));
    const DeviceView dst{{1, 0, 1}, n * 4, DType::u32, {n}};
    const Backend send = [&](Source from, Target to, std::size_t bytes) {
        const auto offset = std::get<Region>(to).offset;
        std::memcpy(std::as_writable_bytes(std::span(output)).data() + offset,
                    std::get<0>(from).data(), bytes);
    };
    const auto calls = 1 + (n - 1) / (cap / 4);
    bench::measure(state, n, [&] {
        const auto result = transfer(src, dst, send, cap);
        return result.bytes == n * 4 && result.calls == calls && output.back() == n;
    });
    if (input != output) {
        state.SkipWithError("Incorrect external transfer");
    }
}

BENCHMARK(HostTransfer)->Arg(1024)->Arg(262144);
BENCHMARK(ChunkedHostBackend)->Arg(4097)->Arg(65536)->Arg(2097152);
} // namespace
} // namespace didpix::tensor
