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

// Retain a small score after a full-frame stage and report live payload capacity.
void RetainSmall(benchmark::State &state) {
    const size_t n = state.range(0);
    const Type t{Kind::tensor, "C", "u8"};
    const Layout big{{n}, 1}, small{{1}, 1};
    const RunKey key{1,
                     0,
                     7,
                     0,
                     false,
                     1,
                     "cpu",
                     0,
                     {{0, 7, 2, {n}, t}},
                     {{1, {1, 1}, 3, {}}, {2, {1, 1}, 3, {}}, {3, {1, 1}, 3, {}}}};
    const Recording record(key, {{1, false, {}}, {2, false, {}}, {3, false, {}}});
    Graph graph({1,
                 {{0, "raw", t}},
                 {{1, {1, 1}, {{0, t}}, {{0, t}}},
                  {2, {1, 1}, {{0, t}}, {{0, t}}},
                  {3, {1, 1}, {{0, t}}, {{0, t}}}},
                 {{{{}, 0}, 1, 0}, {{1, 0}, 2, 0}, {{2, 0}, 3, 0}},
                 {{0, "out", {3, 0}}}});
    Plan p(std::move(graph), {big},
           {{1, {1, 1}, {big}}, {2, {1, 1}, {small}}, {3, {1, 1}, {small}}}, std::array<Id, 1>{0},
           {.retained = 1});
    auto copy = [](Call c) {
        std::memcpy(c.outputs[0].bytes.data(), c.inputs[0].bytes.data(), c.outputs[0].bytes.size());
    };
    Runner runner(std::move(p), {{1, {1, 1}, 3, copy}, {2, {1, 1}, 3, copy}, {3, {1, 1}, 3, copy}});
    std::vector<std::byte> bytes(n, std::byte{23});
    const std::array feeds{Feed{0, {7, 2}, big, bytes}};
    Workspace ws;
    std::vector<Result> results;
    results.reserve(8);
    size_t retained = 0;
    bench::measure(state, 8, [&] {
        results.clear();
        retained = 0;
        for (unsigned i = 0; i < 8; ++i) {
            results.push_back(runner.run_with(ws, feeds, key, record));
            const auto &output = results.back().outputs.front();
            if (output.bytes().size() != 1 || output.bytes()[0] != std::byte{23}) {
                return false;
            }
            retained += output.storage->capacity();
        }
        return true;
    });
    state.counters["retained_bytes"] = static_cast<double>(retained);
}

BENCHMARK(RetainSmall)->Arg(6220800);
} // namespace
} // namespace didpix::pipe
