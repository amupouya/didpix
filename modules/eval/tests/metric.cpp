#include <didpix/eval/metric.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Metric, CountsAndLargeValues) {
    auto m = rates({2, 1, 2});
    EXPECT_DOUBLE_EQ(*m.precision.value, 2. / 3);
    EXPECT_DOUBLE_EQ(*m.recall.value, .5);
    EXPECT_DOUBLE_EQ(*m.f1.value, 4. / 7);
    EXPECT_DOUBLE_EQ(*m.iou.value, .4);
    EXPECT_DOUBLE_EQ(*rates({UINT64_MAX, UINT64_MAX, 0}).f1.value, 2. / 3);
}

TEST(Metric, UndefinedAndZeroAreDistinct) {
    auto m = rates({0, 0, 2});
    EXPECT_EQ(m.precision.reason, Missing::no_predictions);
    EXPECT_EQ(m.f1.value, 0);
    EXPECT_EQ(mean(std::array{m.precision, m.f1}).value, 0);
    EXPECT_EQ(mean({}).reason, Missing::no_classes);
    EXPECT_THROW(check_unit(-.1), std::invalid_argument);
}
} // namespace didpix::eval
