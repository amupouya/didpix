#include <didpix/predict/track.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::predict {
namespace {
constexpr geo::XYXY a{0, 0, 3, 2}, b{6, 0, 9, 2}, shift{1, 0, 4, 2};

TEST(Tracker, KeepsUniqueMatchesAtThresholdAndBreaksAtGaps) {
    Tracker t;
    EXPECT_EQ(t.update(0, std::array{a, b}), (std::vector<uint64_t>{1, 2}));
    EXPECT_EQ(t.update(1, std::array{b, shift}), (std::vector<uint64_t>{2, 1}));
    EXPECT_EQ(t.update(3, std::array{b})[0], 3u);
    EXPECT_TRUE(t.update(4, {}).empty());
    EXPECT_EQ(t.update(5, std::array{b})[0], 4u);
    t.cut();
    EXPECT_EQ(t.update(0, std::array{b})[0], 5u);
}

TEST(Tracker, NeverCopiesAnIdentityAcrossATie) {
    Tracker t;
    (void)t.update(0, std::array{a});
    EXPECT_EQ(t.update(1, std::array{a, a}), (std::vector<uint64_t>{2, 3}));
    EXPECT_EQ(t.update(2, std::array{a})[0], 4u);
}

TEST(Tracker, PreservesReversedVerticalIdentitiesAndIsolatesTies) {
    Tracker t;
    std::vector<geo::XYXY> boxes;
    for (int i = 0; i < 2048; ++i) {
        boxes.push_back({0, double(i), 1, double(i + 1)});
    }
    (void)t.update(0, boxes);
    std::vector<geo::XYXY> next(boxes.rbegin(), boxes.rend());
    next.push_back(boxes.front());
    const auto ids = t.update(1, next);
    ASSERT_EQ(ids.size(), 2049u);
    for (size_t j = 0; j < 2047; ++j) {
        EXPECT_EQ(ids[j], 2048 - j);
    }
    EXPECT_EQ(ids[2047], 2049u);
    EXPECT_EQ(ids[2048], 2050u);
}

TEST(Tracker, FailurePreservesPriorFrame) {
    Tracker t(.5, 1);
    const geo::XYXY bad{0, 0, 0, 1};
    EXPECT_THROW((void)t.update(1, std::array{bad}), std::invalid_argument);
    (void)t.update(1, std::array{a});
    EXPECT_THROW((void)t.update(1, std::array{a}), std::invalid_argument);
    EXPECT_THROW((void)t.update(2, std::array{bad}), std::invalid_argument);
    EXPECT_THROW((void)t.update(2, std::array{a, b}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)t.update(2, std::array{a}, stop.get_token()), std::runtime_error);
    EXPECT_EQ(t.update(2, std::array{shift})[0], 1u);
    EXPECT_THROW((void)Tracker(0), std::invalid_argument);
}
} // namespace
} // namespace didpix::predict
