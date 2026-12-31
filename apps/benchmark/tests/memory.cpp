#include <didpix/apps/benchmark/memory.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Memory, PreservesTransientPeaksAndMethod) {
    auto m = baseline(Counter::process_rss, "pid", 10, 95);
    EXPECT_FALSE(comparable(m, m));
    observe(m, 10, 120);
    observe(m, 20, 20);
    EXPECT_EQ(m.growth(), 25);
    EXPECT_EQ(m.readings, 3);
    auto b = m;
    EXPECT_TRUE(comparable(m, b));
    b.period = 11;
    EXPECT_FALSE(comparable(m, b));
    b = m;
    b.kind = Counter::reserved;
    EXPECT_FALSE(comparable(m, b));
}

TEST(Memory, RejectsInvalidScopeAndReversedTime) {
    EXPECT_THROW((void)baseline(Counter::device_used, "all", 0, 10), std::invalid_argument);
    auto m = baseline(Counter::live, "arena", 0, 10, 5);
    EXPECT_THROW(observe(m, 4, 50), std::invalid_argument);
    observe(m, 6, UINT64_MAX);
    EXPECT_EQ(m.growth(), UINT64_MAX - 10);
}
} // namespace didpix::apps::benchmark
