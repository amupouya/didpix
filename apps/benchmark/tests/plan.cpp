#include "fixture.hpp"
#include <didpix/apps/benchmark/plan.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Plan, AlternatesAndPreservesUnsupportedCases) {
    auto a = test::spec(), b = a;
    b.device = "cuda:0";
    Spec configs[] = {a, b, a};
    auto p =
        plan({"id", false, 0, {{1, 2, {3}}}}, configs, {.blocks = 2},
             [](const Spec &s, const Layout &) { return s.device == "cpu" ? "" : "No provider"; });
    EXPECT_EQ(p.cases[0].layout, p.cases[2].layout);
    EXPECT_EQ(p.cases[1].excluded, "No provider");
    EXPECT_EQ(p.order, (std::vector<Trial>{{0, 0}, {2, 0}, {2, 1}, {0, 1}}));
}

TEST(Plan, NeverTruncatesTimingsToFit) {
    Spec one[] = {test::spec()};
    Workload w{"one", false, 0, {{1, 1, {2}}, {2, 1, {2}}}};
    auto p = plan(w, one, {.blocks = 2, .max_samples = 3});
    EXPECT_TRUE(p.order.empty());
    EXPECT_FALSE(p.cases[0].excluded.empty());
    EXPECT_THROW((void)plan(w, one, {.blocks = 0}), std::invalid_argument);
}
} // namespace didpix::apps::benchmark
