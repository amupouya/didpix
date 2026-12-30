#include "check.hpp"
#include <didpix/apps/debugger/capture.hpp>

namespace didpix::apps::debugger {
namespace {
void CapturePaddedPixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes((n + 16) * n, std::byte{7});
    bytes[n + 16] = std::byte{23};
    tensor::View v(bytes, tensor::DType::u8, tensor::Layout({n, n}, {n + 16, 1}));
    bench::measure(state, n * n, [&] {
        Capture c(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = n * n}});
        return c.record({3, {1, 2}, 0}, v) && c.trace().captured() == n * n &&
               c.trace().entries()[0].bytes[n] == std::byte{23};
    });
}

BENCHMARK(CapturePaddedPixels)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::debugger
