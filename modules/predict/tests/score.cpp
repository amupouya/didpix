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

TEST(Score, WideStridedSoftmaxKeepsTheExactWinnerBeyondTheWorkspace) {
    constexpr size_t n = 4097;
    std::vector<Channel> channels(n, Channel{8});
    channels.front().label.reset();
    channels[1].threshold = 1;
    Classes labels(ann::Schema(1, {{8, "bird"}}), std::move(channels), Activation::softmax);
    std::vector<float> logits(2 * n, 0);
    logits[0] = logits[2] = logits[2048] = logits[2 * n - 2] = 1000;
    std::vector<Score> ranked;
    labels.rank(logits, ranked, 1, .5, 2);
    ASSERT_EQ(ranked.size(), 1u);
    EXPECT_EQ(ranked[0].channel, 1024u);
    EXPECT_DOUBLE_EQ(ranked[0].value, .125);
    labels.rank(logits, ranked, 2, .5, 2);
    ASSERT_EQ(ranked.size(), 2u);
    EXPECT_EQ(ranked[1].channel, n - 1);
    logits[0] = NAN;
    EXPECT_THROW(labels.rank(logits, ranked, 1, .5, 2), std::invalid_argument);
    logits[0] = 0;
    logits[2 * n - 2] = -INFINITY;
    EXPECT_THROW(labels.rank(logits, ranked, 1, .5, 2), std::invalid_argument);
}

TEST(Score, ZeroWeightTiesRetainFirstAllowedLabelAndRejectInvalidBackground) {
    Classes labels(ann::Schema(1, {{9, "car"}}), {{}, {9, .1}, {9}, {9}}, Activation::probability);
    std::vector<Score> ranked;
    labels.rank(std::array{1.f, .9f, .1f, 1.f}, ranked, 1, 0);
    ASSERT_EQ(ranked.size(), 1u);
    EXPECT_EQ(ranked[0].channel, 2u);
    EXPECT_THROW(labels.rank(std::array{2.f, .9f, .1f, 1.f}, ranked, 1, 0), std::invalid_argument);
}
} // namespace didpix::predict
