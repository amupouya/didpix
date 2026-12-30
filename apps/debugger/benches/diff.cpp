#include "check.hpp"
#include <didpix/apps/debugger/diff.hpp>

namespace didpix::apps::debugger {
namespace {
void measure_trace(benchmark::State &state, bool first) {
    const auto n = static_cast<unsigned>(state.range(0));
    Capture capture(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 2 * n}});
    std::vector<std::byte> bytes(n);
    tensor::View x{bytes, tensor::DType::u8, tensor::Layout({n})};
    capture.record({1, {}, 0}, x);
    const auto changed = first ? 0u : n - 1;
    bytes[changed] = std::byte{1};
    capture.record({2, {}, 0}, x);
    Timeline timeline(std::move(capture));
    bench::measure(state, n, [&] {
        auto delta = diff(timeline, {1}, timeline, {2});
        return delta.values && delta.values->first == changed && delta.values->mismatches == 1 &&
               delta.values->finite_pairs == n;
    });
}

void DiffTrace(benchmark::State &state) {
    measure_trace(state, false);
}

void DiffTraceEarly(benchmark::State &state) {
    measure_trace(state, true);
}

BENCHMARK(DiffTrace)->Arg(1024)->Arg(65536)->Arg(4194304);
BENCHMARK(DiffTraceEarly)->Arg(65536)->Arg(4194304);
} // namespace
} // namespace didpix::apps::debugger
