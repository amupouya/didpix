#include <didpix/predict/score.hpp>
#include <cmath>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Score, BackgroundParticipatesInSoftmaxAndTiesKeepChannelOrder) {
    ann::Schema s(7, {{12, "car"}, {8, "bird"}});
    Classes c(s, {{12}, {}, {8}}, Activation::softmax);
    std::vector<Score> out;
    c.rank(std::array{1000.f, 1000.f, 1000.f}, out, 2);
    ASSERT_EQ(out.size(), 2u);
    EXPECT_EQ(out[0].label, 12u);
    EXPECT_DOUBLE_EQ(out[1].value, 1. / 3);
    EXPECT_EQ(c.version(), 7u);
}

TEST(Score, StrideThresholdObjectnessAndBadData) {
    ann::Schema s(1, {{8, "bird"}});
    Classes c(s, {{}, {8, .25}}, Activation::sigmoid);
    std::vector<Score> out;
    c.rank(std::array{-1000.f, 9.f, 0.f}, out, 1, .5, 2);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(out.front().value, .25);
    EXPECT_FALSE(c.resolve(1, .24));
    EXPECT_THROW(c.rank(std::array{1.f}, out), std::invalid_argument);
    EXPECT_THROW(c.rank(std::array{1.f, NAN}, out), std::invalid_argument);
    EXPECT_THROW((void)Classes(s, {{9}}, Activation::probability), std::invalid_argument);
}
} // namespace didpix::predict
