#include "fixture.hpp"
#include <didpix/apps/benchmark/run.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
namespace {
Plan trial(size_t workers = 1) {
    Spec s = test::spec();
    s.batch = 2;
    s.workers = workers;
    return plan({"ids", false, 0, {{1, 1, {2}}, {2, 1, {2}}, {3, 1, {2}}}}, {&s, 1},
                {.warmups = 2, .blocks = 3});
}
} // namespace

TEST(Run, OneFactoryAndSeparateStartupWithShortTail) {
    Tick tick = 0;
    int setups = 0, calls = 0, progress = 0;
    Hooks h{};
    h.now = [&] { return tick; };
    h.progress = [&](Trial, const Block &) {
        ++progress;
        tick += 100;
    };
    auto x = run(
        trial(),
        [&](size_t, size_t) {
            ++setups;
            tick += 50;
            return Worker{[&](Call c) {
                              ++calls;
                              tick += c.rows.size() * 10;
                          },
                          true, 10, 40};
        },
        h);
    auto &r = x.runs[0];
    ASSERT_EQ(r.blocks.size(), 3u);
    EXPECT_EQ(progress, 3);
    EXPECT_EQ(setups, 1);
    EXPECT_EQ(calls, 9);
    EXPECT_EQ(r.startup[0].setup, 50u);
    EXPECT_EQ(r.startup[0].first, 20);
    EXPECT_EQ(r.startup[0].warmups, (std::vector<Tick>{10, 20}));
    EXPECT_EQ(summarize(x.workload, r.blocks).wall, 90u);
}

TEST(Run, CancelAndRetainFailure) {
    std::stop_source stop;
    Hooks h{};
    h.stop = stop.get_token();
    auto x = run(
        trial(),
        [&](size_t, size_t) {
            return Worker{[&](Call c) {
                if (c.phase == Phase::steady) {
                    stop.request_stop();
                }
            }};
        },
        h);
    ASSERT_EQ(x.runs[0].blocks.size(), 1u);
    EXPECT_EQ(x.runs[0].blocks[0].samples.size(), 1u);
    EXPECT_EQ(x.runs[0].issue, "Cancelled");
    auto y = run(trial(), [](size_t, size_t) {
        return Worker{[](Call c) {
            if (c.phase == Phase::steady) {
                throw std::runtime_error("private source path");
            }
        }};
    });
    EXPECT_EQ(y.runs[0].issue, "Worker failed");
    EXPECT_EQ(summarize(y.workload, y.runs[0].blocks).failed, 2u);
}

TEST(Run, ConcurrentWorkersCoverEachRowOnce) {
    auto x = run(trial(2), [](size_t, size_t) { return Worker{[](Call) {}}; });
    EXPECT_EQ(x.runs[0].startup.size(), 2u);
    EXPECT_EQ(summarize(x.workload, x.runs[0].blocks).completed.items, 9u);
}

TEST(Run, BackpressureAndMonitorUseDifferentBoundaries) {
    Tick tick = 0;
    Hooks h{};
    h.now = [&] { return tick; };
    h.monitor = [&](Trial) {
        tick += 500;
        return [&](Tick wall) {
            auto m = baseline(Counter::live, "owned", 0, 10);
            observe(m, wall, 42);
            tick += 100;
            return std::vector{m};
        };
    };
    auto x = run(
        trial(),
        [&](size_t, size_t) {
            return Worker{[&](Call c) {
                tick += 10;
                if (c.phase != Phase::steady) {
                    return;
                }
                if (c.first == 0) {
                    c.receipts = {{Status::rejected}, {Status::dropped}};
                } else {
                    c.receipts = {{Status::done, 55, true}};
                }
            }};
        },
        h);
    auto &r = x.runs[0];
    auto s = summarize(x.workload, r.blocks);
    EXPECT_EQ(s.wall, 60u);
    EXPECT_EQ(s.completed.items, 3u);
    EXPECT_EQ(s.rejected, 3u);
    EXPECT_EQ(s.dropped, 3u);
    EXPECT_EQ(s.late, 3u);
    EXPECT_EQ(s.request.median, 55);
    ASSERT_EQ(r.blocks.size(), 3u);
    EXPECT_EQ(r.blocks[0].memory.at(0).growth(), 32u);
    EXPECT_EQ(r.teardown, 0);
}

TEST(Run, NoSetupForCancelledOrExcludedWork) {
    std::stop_source stop;
    stop.request_stop();
    Hooks h{};
    h.stop = stop.get_token();
    size_t calls = 0;
    auto factory = [&](size_t, size_t) {
        ++calls;
        return Worker{};
    };
    auto x = run(trial(), factory, h);
    EXPECT_EQ(x.runs[0].issue, "Cancelled");
    EXPECT_EQ(calls, 0u);
    auto p = trial();
    p.cases[0].excluded = "No sensor";
    auto y = run(std::move(p), factory);
    EXPECT_EQ(y.runs[0].excluded, "No sensor");
    EXPECT_EQ(calls, 0u);
}

} // namespace didpix::apps::benchmark
