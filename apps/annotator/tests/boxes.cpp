#include <didpix/apps/annotator/boxes.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace didpix::apps::annotator {

TEST(Boxes, ReverseDrawingNudgeAndFixedCorner) {
    auto b = box({4, 6}, {1, 2});
    EXPECT_EQ(drag(b, {1, 0}), (geo::XYXY{2, 2, 5, 6}));
    EXPECT_EQ(drag(b, {-1, 1}, {-1, 1}), (geo::XYXY{0, 2, 4, 7}));
    EXPECT_THROW((void)drag(b, {3, 0}, {-1, 0}), std::invalid_argument);
    EXPECT_THROW((void)box({0, 0}, {0, 1}), std::invalid_argument);
}

TEST(Boxes, RotatedAxisAndQuarterTurns) {
    geo::OBB b{3, 4, 2, 1, 0};
    auto q = turn(b, std::numbers::pi / 2);
    auto larger = drag(q, {0, 2}, {1, 0});
    EXPECT_DOUBLE_EQ(larger.cy, 5);
    EXPECT_DOUBLE_EQ(larger.w, 4);
    for (int i = 1; i < 4; i++) {
        q = turn(q, std::numbers::pi / 2);
    }
    EXPECT_EQ(q, b);
    EXPECT_THROW((void)turn(b, NAN), std::invalid_argument);
}

} // namespace didpix::apps::annotator
