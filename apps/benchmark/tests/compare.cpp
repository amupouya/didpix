#include "fixture.hpp"
#include <didpix/apps/benchmark/compare.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
namespace {
Experiment paired() {
    Experiment x{{"set", false, 0, {{1, 1, {2}}}}, {.blocks = 6}, {}};
    for (Tick t : {100, 75, 102}) {
        auto &r = x.runs.emplace_back();
        r.spec = test::spec();
        r.evidence = evaluation("split", "accuracy", 1, .9);
        for (uint32_t i = 0; i < 6; ++i) {
            r.blocks.push_back({i, t, {{0, 1, 0, 0, t, {}, {}}}, {}, {}});
        }
    }
    x.runs[1].spec.build = "new";
    return x;
}
} // namespace

TEST(Compare, PairedImprovementAndRegressionRequireAnIndependentControl) {
    auto x = paired();
    Requirements rules{};
    rules.allowed = {Axis::build};
    rules.control = 2;
    auto c = compare(x, 0, x, 1, rules);
    EXPECT_EQ(c.verdict, Verdict::improved);
    EXPECT_EQ(c.time, .75);
    EXPECT_EQ(c.throughput, 4. / 3);
    EXPECT_EQ(c.upper, .75);
    for (auto &b : x.runs[1].blocks) {
        b.wall = 120;
    }
    EXPECT_EQ(compare(x, 0, x, 1, rules).verdict, Verdict::regressed);
    x.runs[1].blocks.pop_back();
    EXPECT_EQ(compare(x, 0, x, 1, rules).missing, 1u);
    EXPECT_EQ(compare(x, 0, x, 1, rules).verdict, Verdict::descriptive);
}

TEST(Compare, NoWinnerOnUnverifiedQualityBudgetOrUndeclaredAxis) {
    auto x = paired();
    EXPECT_EQ(compare(x, 0, x, 1).verdict, Verdict::invalid);
    Requirements rules{};
    rules.allowed = {Axis::build};
    rules.control = 2;
    rules.max_request_p95 = 100;
    EXPECT_EQ(compare(x, 0, x, 1, rules).verdict, Verdict::descriptive);
    rules.max_request_p95.reset();
    x.runs[1].evidence = {};
    EXPECT_EQ(compare(x, 0, x, 1, rules).verdict, Verdict::descriptive);
    x.runs[1].evidence = parity("ref");
    x.runs[1].evidence.mismatches = 1;
    EXPECT_EQ(compare(x, 0, x, 1, rules).verdict, Verdict::invalid);
}

TEST(Compare, IndependentEvidenceAndMemoryRequirements) {
    auto x = paired();
    auto y = x;
    Requirements rules{};
    rules.allowed = {Axis::build};
    rules.control = 2;
    auto scope = baseline(Counter::reserved, "pool", 0, 10);
    observe(scope, 50, 21);
    for (auto &b : y.runs[1].blocks) {
        b.memory.push_back(scope);
    }
    rules.counter = scope;
    rules.max_peak = 20;
    EXPECT_EQ(compare(x, 0, y, 1, rules).verdict, Verdict::descriptive);
    rules.max_peak = 21;
    EXPECT_EQ(compare(x, 0, y, 1, rules).verdict, Verdict::improved);
    y.workload.samples[0].revision++;
    EXPECT_EQ(compare(x, 0, y, 1, rules).verdict, Verdict::invalid);
}

} // namespace didpix::apps::benchmark
