#include "check.hpp"
#include <didpix/pipe/run.hpp>
#include <algorithm>
#include <array>
#include <cstring>

namespace didpix::pipe {
namespace {

// Two full-width copy stages expose scheduling and storage costs without
// a codec or inference backend. The returned product always owns its bytes.
template <bool reuse>
void RunFrames(benchmark::State &state) {
    const size_t size = state.range(0);
    const Type type{Kind::tensor, "C", "u8"};
    const Layout layout{{size}, 1};
    const RunKey key{1,
                     0,
                     7,
                     0,
                     false,
                     1,
                     "cpu",
                     0,
                     {{0, 7, 2, {size}, type}},
                     {{1, {1, 1}, 3, {}}, {2, {1, 1}, 3, {}}}};
    const Recording record(key, {{1, false, {}}, {2, false, {}}});
    Graph graph({1,
                 {{0, "raw", type}},
                 {{1, {1, 1}, {{0, type}}, {{0, type}}}, {2, {1, 1}, {{0, type}}, {{0, type}}}},
                 {{{{}, 0}, 1, 0}, {{1, 0}, 2, 0}},
                 {{0, "prepared", {2, 0}}}});
    Plan plan(std::move(graph), {layout}, {{1, {1, 1}, {layout}, size / 2}, {2, {1, 1}, {layout}}},
              std::array<Id, 1>{0});
    auto copy = [](Call call) {
        const auto src = call.inputs[0].bytes;
        std::memcpy(call.outputs[0].bytes.data(), src.data(), src.size());
    };
    Runner runner(std::move(plan), {{1, {1, 1}, 3, copy}, {2, {1, 1}, 3, copy}});
    std::vector<std::byte> bytes(size, std::byte{23});
    bytes.front() = std::byte{1};
    const std::array feeds{Feed{0, {7, 2}, layout, bytes}};
    Workspace workspace;
    auto run = [&] {
        if constexpr (reuse) {
            return runner.run_with(workspace, feeds, key, record);
        } else {
            return runner.run(feeds, key, record);
        }
    };
    bench::measure(state, size, [&] {
        const auto result = run();
        const auto output = result.outputs.front().bytes();
        return output.size() == size && output.front() == bytes.front() &&
               output.back() == bytes.back();
    });
    const auto checked = run();
    if (!std::ranges::equal(checked.outputs.front().bytes(), bytes)) {
        state.SkipWithError("Wrong pipeline payload");
    }
}

BENCHMARK_TEMPLATE(RunFrames, false)->Arg(4096)->Arg(491520)->Arg(6220800);
BENCHMARK_TEMPLATE(RunFrames, true)->Arg(4096)->Arg(491520)->Arg(6220800);
} // namespace
} // namespace didpix::pipe
