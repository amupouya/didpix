#include <didpix/apps/review/budget.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::apps::review {

TEST(Budget, EstimateFromHistoryOrExplicitRate) {
    std::uint64_t history[]{20000, 40000};
    EXPECT_EQ(estimate(3600000, history), at_rate(3600000, 120));
    auto s = slots(at_rate(1800000, 120), 39);
    EXPECT_EQ(s.total, 39u);
    EXPECT_EQ(s.audit, 3u);
    EXPECT_EQ(s.work(), 36u);
    EXPECT_EQ(at_rate(59999, 60).count, 0u);
}

TEST(Budget, FullWidthAndInvalidInputs) {
    EXPECT_EQ(slots({SIZE_MAX, 10000}, SIZE_MAX).audit, SIZE_MAX);
    EXPECT_THROW((void)estimate(100, {}), std::invalid_argument);
    EXPECT_THROW((void)at_rate(UINT64_MAX, UINT32_MAX), std::overflow_error);
    EXPECT_THROW((void)slots({2, 10001}, 2), std::invalid_argument);
}

} // namespace didpix::apps::review
