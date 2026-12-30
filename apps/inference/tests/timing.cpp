#include <didpix/apps/inference/timing.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Timing, UnknownDiffersFromMeasuredZero) {
    auto t = timing({{}, Duration(3), Duration(11), Duration(0), true});
    EXPECT_TRUE(t.cold);
    EXPECT_FALSE(t.at(Stage::queue));
    EXPECT_EQ(t.at(Stage::decode), Duration::zero());
    t.record(Stage::queue, Duration(5));
    EXPECT_EQ(t.work(), Duration(19));
    EXPECT_THROW(t.record(Stage::execute, Duration(5)), std::invalid_argument);
}

TEST(Timing, RejectsNegativeDurationsAndTotalOverflow) {
    Timing t;
    EXPECT_THROW(t.record(Stage::render, Duration(-1)), std::invalid_argument);
    t.record(Stage::acquire, Duration::max());
    t.record(Stage::decode, Duration(1));
    EXPECT_THROW((void)t.work(), std::overflow_error);
}

} // namespace didpix::apps::inference
