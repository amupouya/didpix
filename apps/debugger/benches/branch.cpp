#include "check.hpp"
#include <didpix/apps/debugger/branch.hpp>

namespace didpix::apps::debugger {
namespace {
void FindDivergingBranch(benchmark::State &state) {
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
    bench::measure(state, n, [&] {
        auto r = compare(a, b);
        return r.first.size() == 1 && r.first.front().ports.actual.stage == 1 && !r.incomplete();
    });
}

BENCHMARK(FindDivergingBranch)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::debugger
