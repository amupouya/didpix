#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
constexpr XYXY rect{-1, 2, 4, 8};

TEST(Relations, HalfOpenMembership) {
    EXPECT_TRUE(contains(rect, -1, 2));
    EXPECT_TRUE(contains(rect, 3.999, 7.999));
    EXPECT_FALSE(contains(rect, 4, 3));
    EXPECT_FALSE(contains(rect, 2, 8));
    EXPECT_FALSE(contains(rect, -1.001, 2));
    EXPECT_TRUE(contains(rect, rect));
    EXPECT_TRUE(contains(rect, {1, 2, 4, 5}));
    EXPECT_FALSE(contains(rect, {1, 2, 5, 5}));
}

TEST(Relations, CornerEdgeAndGap) {
    for (auto other : {XYXY{4, 5, 6, 9}, XYXY{4, 8, 7, 10}}) {
        EXPECT_TRUE(touches(rect, other));
        EXPECT_TRUE(touches(other, rect));
        EXPECT_FALSE(intersection(rect, other));
    }
    const XYXY gap{4, 9, 6, 10};
    EXPECT_FALSE(touches(rect, gap));
    EXPECT_FALSE(intersection(rect, gap));
    EXPECT_EQ(enclosing(rect, gap), (XYXY{-1, 2, 6, 10}));
}

TEST(Relations, ContainmentAndPartialOverlap) {
    const XYXY other{1, 1, 7, 5};
    EXPECT_FALSE(touches(rect, other));
    EXPECT_FALSE(touches(rect, rect));
    EXPECT_EQ(intersection(rect, other), (XYXY{1, 2, 4, 5}));
    EXPECT_EQ(intersection(rect, rect), rect);
    EXPECT_EQ(enclosing(other, rect), (XYXY{-1, 1, 7, 8}));
}

TEST(Relations, RejectsInvalidGeometry) {
    EXPECT_THROW((void)contains(rect, std::numeric_limits<double>::quiet_NaN(), 0),
                 std::invalid_argument);
    EXPECT_THROW((void)contains(XYXY{}, rect), std::invalid_argument);
    EXPECT_THROW((void)touches(rect, XYXY{}), std::invalid_argument);
    EXPECT_THROW((void)intersection(XYXY{}, rect), std::invalid_argument);
    EXPECT_THROW((void)enclosing(rect, XYXY{}), std::invalid_argument);
}

} // namespace
