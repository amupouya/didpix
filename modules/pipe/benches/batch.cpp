#include "check.hpp"
#include <didpix/pipe/batch.hpp>

namespace didpix::pipe {
namespace {
void DispatchOfflineJobs(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Type type{Kind::tensor, "C", "u8"};
    Layout layout{{1}, 1};
    RunKey key{1, 0, 7, 0, false, 1, "cpu", 0, {{0, 7, 2, {1}, type}}, {{9, {1, 1}, 3, {}}}};
    Graph graph({1,
                 {{0, "sensor", type}},
                 {{9, {1, 1}, {{0, type}}, {{0, type}}}},
                 {{{{}, 0}, 9, 0}},
                 {{0, "prepared", {9, 0}}}});
    Plan plan(std::move(graph), {layout}, {{9, {1, 1}, {layout}, 3}}, std::array<Id, 1>{0});
    Runner runner(std::move(plan), {{9, {1, 1}, 3, [](Call call) {
                                         call.outputs[0].bytes[0] = call.inputs[0].bytes[0];
                                     }}});
    Recording record{key, {{9, false, {}}}};
    std::vector<std::byte> pixels(n);
    std::vector<Feed> feeds;
    feeds.reserve(n);
    std::vector<Job> jobs;
    for (unsigned i = 0; i < n; ++i) {
        pixels[i] = std::byte(i % 256);
        feeds.push_back({0, {7, 2}, layout, std::span(pixels).subspan(i, 1)});
        jobs.push_back({100 + i, i, Request{std::span(feeds).last(1), key, record}});
    }
    bench::measure(state, n, [&] {
        size_t seen = 0;
        auto report = batch(runner, jobs,
                            [&](const Receipt &r) {
                                if (r.result && r.result->outputs[0].bytes()[0] == pixels[seen]) {
                                    ++seen;
                                }
                            },
                            {.queue = 2});
        return report.produced == n && seen == n;
    });
}

BENCHMARK(DispatchOfflineJobs)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::pipe
