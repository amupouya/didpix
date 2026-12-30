#include <didpix/apps/splitter/targets.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterTargets, FractionalSharesTieByIdAndConserveEverySample) {
    Weight weights[] = {{9, 1}, {4, 8}, {7, 1}, {0, 0}};
    auto t = targets(13, weights);
    EXPECT_EQ(t, (std::vector<Target>{{0, 0, 0}, {4, 11, 0.8}, {7, 1, 0.1}, {9, 1, 0.1}}));
    t = targets(5, weights);
    EXPECT_EQ(t[2].count, 1u);
    EXPECT_EQ(t[3].count, 0u);
    EXPECT_EQ(targets(0, weights)[1].count, 0u);
}

TEST(SplitterTargets, FullWidthTotalsAndInvalidWeights) {
    Weight weights[] = {{0, 1}, {1, 1}};
    auto t = targets(UINT64_MAX, weights);
    EXPECT_EQ(t[0].count, UINT64_MAX / 2 + 1);
    EXPECT_EQ(t[1].count, UINT64_MAX / 2);
    EXPECT_THROW((void)targets(1, weights, {.output = 1}), std::length_error);
    weights[1].weight = UINT32_MAX;
    EXPECT_THROW((void)targets(1, weights), std::overflow_error);
    weights[1] = {0, 1};
    EXPECT_THROW((void)targets(1, weights), std::invalid_argument);
    EXPECT_THROW((void)targets(0, {}), std::invalid_argument);
}

TEST(SplitterTargets, ApportionmentIsIndependentOfInputOrderAcrossRemainders) {
    Weight a[]{{1, 8}, {2, 1}, {3, 1}}, b[]{{3, 1}, {1, 8}, {2, 1}};
    for (std::uint64_t n = 0; n < 1024; ++n) {
        const auto result = targets(n, a);
        ASSERT_EQ(result, targets(n, b)) << n;
        ASSERT_EQ(result.size(), 3u);
        EXPECT_EQ(result[0].count + result[1].count + result[2].count, n);
        for (size_t i = 0; i < result.size(); ++i) {
            const auto quota = n * a[i].weight;
            EXPECT_GE(result[i].count, quota / 10);
            EXPECT_LE(result[i].count, (quota + 9) / 10);
        }
    }
}
} // namespace didpix::apps::splitter
