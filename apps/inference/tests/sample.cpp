#include <didpix/apps/inference/sample.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Sample, TimeWindowSeparatesUnknownTimesFromDeliberateSkips) {
    media::Stamp stamps[]{{0}, {3}, {}, {8}, {8}, {15}};
    media::Timeline t({1, 1000}, stamps);
    auto result = sample(t, {.window = {{0, 15000000}}, .spacing_ns = 5000000});
    EXPECT_EQ(result.order, (std::vector<size_t>{0, 3}));
    EXPECT_EQ(result.untimed, (std::vector<size_t>{2}));
    EXPECT_EQ(result.excluded, 3u);
    EXPECT_EQ(sample(t).order.size(), 6u);
}

TEST(Sample, StrideDoesNotWrapAndCapacityNeverSilentlyTruncates) {
    media::Stamp stamps[]{{0}, {1}, {2}};
    media::Timeline t({}, stamps);
    EXPECT_EQ(sample(t, {1, SIZE_MAX}).order, (std::vector<size_t>{1}));
    EXPECT_THROW((void)sample(t, {0, 0}), std::invalid_argument);
    EXPECT_THROW((void)sample(t, {}, 2), std::length_error);
}

} // namespace didpix::apps::inference
