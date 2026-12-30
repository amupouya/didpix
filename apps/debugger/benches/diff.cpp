#include "check.hpp"
#include <didpix/apps/debugger/diff.hpp>

namespace didpix::apps::debugger {
namespace {
void DiffTrace(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Capture capture(Session({}, {}), {{.mode = pipe::TraceMode::all, .capture_bytes = 2 * n}});
    std::vector<std::byte> bytes(n);
    tensor::View x{bytes, tensor::DType::u8, tensor::Layout({n})};
    capture.record({1, {}, 0}, x);
    bytes.back() = std::byte{1};
    capture.record({2, {}, 0}, x);
    Timeline timeline(std::move(capture));
    bench::measure(state, n, [&] {
        auto delta = diff(timeline, {1}, timeline, {2});
        return delta.values && delta.values->first == n - 1;
    });
}

BENCHMARK(DiffTrace)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::apps::debugger
