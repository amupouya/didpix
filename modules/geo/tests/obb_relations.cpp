#include <didpix/geo/obb.hpp>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using std::numbers::pi;

TEST(Relations, BoundsAndAreaUseDifferentAxes) {
    const std::array boxes{OBB{2, 1, 10, 5, std::atan2(4., 3.)}, OBB{3, 5, 8, 2, pi / 2}};
    std::array<XYXY, 2> out{};
    bounds(boxes, out);
    EXPECT_EQ(area(boxes[0]), 50);
    EXPECT_NEAR(out[0].x1, -3, 2e-15);
    EXPECT_NEAR(out[0].x2, 7, 2e-15);
    EXPECT_NEAR(out[0].y1, -4.5, 2e-15);
    EXPECT_NEAR(out[0].y2, 6.5, 2e-15);
    EXPECT_EQ(out[1], (XYXY{2, 1, 4, 9}));
    EXPECT_THROW(bounds(boxes, std::span(out).first(1)), std::invalid_argument);
    EXPECT_THROW((void)area(OBB{0, 0, 1e200, 1e200, 0}), std::range_error);
    EXPECT_THROW((void)area(OBB{0, 0, 1e-200, 1e-200, 0}), std::range_error);
    EXPECT_THROW((void)bounds(OBB{0, 0, 1, -1, 0}), std::invalid_argument);
}

TEST(Relations, MembershipExcludesEmptyPartsOfEnvelope) {
    const OBB b{2, 3, 4, 4, pi / 4};
    EXPECT_TRUE(contains(b, {2, 3}));
    EXPECT_FALSE(covers(b, {4, 5}));
    for (auto p : corners(b)) {
        EXPECT_TRUE(covers(b, p));
        EXPECT_FALSE(contains(b, p));
    }
    EXPECT_TRUE(covers(b, b));
    EXPECT_TRUE(covers(b, OBB{2, 3, 2, 2, 0}));
    EXPECT_FALSE(covers(b, OBB{2, 3, 4, 4, 0}));
    EXPECT_THROW((void)locate(b, {NAN, 0}), std::invalid_argument);
}

TEST(Relations, BatchedMembershipIncludesEdgesAndPreservesGuards) {
    using enum Location;
    const OBB b{0, 0, 6, 2, pi / 2};
    const std::array q{Point2{-1, 0}, Point2{0, 3}, Point2{1.1, 2}, Point2{0, 0}};
    std::array<Location, 6> out{};
    locate(b, q, std::span(out).subspan(1, 4));
    EXPECT_EQ(out, (std::array{outside, boundary, boundary, outside, inside, outside}));
    EXPECT_THROW(locate(b, q, out), std::invalid_argument);
}

TEST(Relations, IntersectionCanHaveEightSides) {
    const OBB a{0, 0, 2, 2, 0}, b{0, 0, 2, 2, pi / 4};
    const auto common = intersection(a, b);
    ASSERT_EQ(common.size(), 1u);
    EXPECT_EQ(common.front().shell.size(), 8u);
    EXPECT_NEAR(area(common), 8 * (std::sqrt(2.) - 1), 1e-14);
    EXPECT_EQ(validate(common).issue, PolyIssue::none);
    EXPECT_TRUE(intersection(a, OBB{2, 0, 2, 2, pi / 2}).empty());
    EXPECT_TRUE(intersection(a, OBB{2, 2, 2, 2, 0}).empty());
    EXPECT_THROW((void)intersection(a, OBB{}), std::invalid_argument);
}

TEST(Relations, CropReturnsActualPolygon) {
    const OBB b{0, 0, 2, 2, pi / 4};
    const auto half = clip(b, {0, -2, 2, 2});
    ASSERT_EQ(half.size(), 1u);
    EXPECT_NEAR(area(half), 2., 1e-14);
    EXPECT_FALSE(contains(half, Point2{1, 1}));
    EXPECT_TRUE(clip(b, {2, 2, 3, 3}).empty());
    EXPECT_THROW((void)clip(b, {0, 0, 0, 2}), std::invalid_argument);
}

} // namespace
