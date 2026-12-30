#include "check.hpp"
#include <didpix/apps/debugger/report.hpp>

namespace didpix::apps::debugger {
namespace {
void CheckLastPixelRegression(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto make = [&](std::byte v) {
        Capture c(Session({{5, 1}, {1, 1}}, {}),
                  {{.mode = pipe::TraceMode::all, .capture_bytes = n}});
        std::vector<std::byte> bytes(n);
        bytes.back() = v;
        c.record({1, {}, 0}, tensor::View(bytes, tensor::DType::u8, tensor::Layout({n})));
        return Timeline(std::move(c));
    };
    auto a = make(std::byte{1}), b = make(std::byte{2});
    bench::measure(state, n, [&] { return check(a, b).verdict == Verdict::fail; });
}

BENCHMARK(CheckLastPixelRegression)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::debugger
