#include <didpix/eval/threshold.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Threshold, CostsChooseAtomicCutoffsWithoutUsingTestData) {
    Curve curve{2, {{}, Missing::no_classes}, {{1, {0, 1, 2}}, {.75, {1, 1, 1}}, {.5, {2, 3, 0}}}};
    EXPECT_EQ(choose(curve, Split::validation, {1, 3}).cutoff, .5);
    EXPECT_EQ(choose(curve, Split::validation, {1, 1.5}).cutoff, .75);
    EXPECT_FALSE(choose(curve, Split::validation, {3, 1}).cutoff);
    EXPECT_THROW((void)choose(curve, Split::test, {1, 1}), std::invalid_argument);
}

TEST(Threshold, EndpointBinsAndTiedConfidence) {
    std::array t{Trial{0, false}, Trial{.5, true}, Trial{.5, false}, Trial{1, true}};
    auto r = calibrate(t, 2);
    EXPECT_EQ(r.bins.at(1).count, 3u);
    EXPECT_EQ(r.ece.value, 0);
    EXPECT_EQ(r.brier.value, .125);
    ASSERT_EQ(r.risk.size(), 3u);
    EXPECT_EQ(r.risk[1].coverage, .75);
    EXPECT_DOUBLE_EQ(r.risk[1].risk, 1. / 3);
    EXPECT_EQ(calibrate({}).ece.reason, Missing::no_samples);
    EXPECT_THROW((void)calibrate(t, 0), std::invalid_argument);
}
} // namespace didpix::eval
