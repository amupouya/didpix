#include <didpix/apps/benchmark/stats.hpp>
#include <gtest/gtest.h>
#include <numeric>

namespace didpix::apps::benchmark {
TEST(Stats, ExactRanksAndTailSupport) {
    std::vector<Tick> v(1000);
    std::iota(v.begin(), v.end(), 1);
    auto d = distribution(v);
    EXPECT_EQ(d.median, 500);
    EXPECT_EQ(d.mad, 250);
    EXPECT_EQ(d.p95, 950);
    EXPECT_EQ(d.p99, 990);
    v.resize(999);
    EXPECT_FALSE(distribution(v).p99);
    v.resize(200);
    EXPECT_EQ(distribution(v).p95, 190);
    v.resize(199);
    EXPECT_FALSE(distribution(v).p95);
    EXPECT_FALSE(distribution({}).median);
    EXPECT_FALSE(per_second(1, 0));
    EXPECT_DOUBLE_EQ(*per_second(UINT64_MAX, 1000000000), static_cast<double>(UINT64_MAX));
}

TEST(Stats, UsesOnlyDeliveredRealUnitsAndOuterWall) {
    Workload w{"frames",
               false,
               0,
               {{1, 1, {2}, {1, 1, 7}}, {2, 2, {2}, {1, 1, 8}}, {3, 1, {1}, {1, 1, 9}}}};
    Block b{0,
            100,
            {{0, 2, 0, 0, 80, {}, {{Status::done, 91, true}, {Status::dropped}}},
             {2, 1, 1, 0, 70, {}, {}}},
            {},
            {}};
    auto s = summarize(w, {&b, 1});
    EXPECT_EQ(s.completed.points, 16);
    EXPECT_EQ(s.completed.frames, 2);
    EXPECT_EQ(s.dropped, 1);
    EXPECT_EQ(s.late, 1);
    EXPECT_EQ(s.incomplete, 1);
    EXPECT_EQ(s.request.median, 91);
    EXPECT_EQ(s.batch.median, 70);
    EXPECT_EQ(per_second(s.completed.frames, s.wall), 20000000);
    b.samples[1].first = 1;
    EXPECT_THROW((void)summarize(w, {&b, 1}), std::invalid_argument);
}
} // namespace didpix::apps::benchmark
