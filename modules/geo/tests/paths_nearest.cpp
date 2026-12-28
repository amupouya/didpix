#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Nearest, EdgeProjectionAndJointTie) {
    const std::array path{Point2{}, Point2{4, 0}, Point2{4, 4}};
    const auto hit = nearest_on_path(Point2{2, 1}, path);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->point, (Point2{2, 0}));
    EXPECT_EQ(hit->source.index, 0u);
    EXPECT_FALSE(hit->source.isolated);
    EXPECT_EQ(hit->source.t, 0.5);
    EXPECT_EQ(hit->distance, 1);
    const auto joint = nearest_on_path(Point2{4, 0}, path);
    ASSERT_TRUE(joint);
    EXPECT_EQ(joint->source.index, 0u);
    EXPECT_EQ(joint->source.t, 1);
}

TEST(Nearest, GapCannotBecomeAnEdge) {
    const std::array path{Point3{0, 0, -2}, Point3{Limits::quiet_NaN(), 0, 0}, Point3{0, 0, 2}};
    const std::array<std::uint8_t, 3> mask{1, 0, 1}, none{};
    const auto hit = nearest_on_path(Point3{}, path, mask);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->distance, 2);
    EXPECT_TRUE(hit->source.isolated);
    EXPECT_EQ(hit->source.index, 0u);
    EXPECT_FALSE(nearest_on_path(Point3{}, path, none));
    EXPECT_FALSE(nearest_on_path(Point2{}, {}));
}

TEST(Nearest, RepeatedEndpointsAndInvalidTail) {
    const std::array path{Point2{}, Point2{}, Point2{1, 2}};
    const auto hit = nearest_on_path(Point2{}, path);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->source.index, 0u);
    EXPECT_EQ(hit->source.t, 0);
    EXPECT_FALSE(hit->source.isolated);
    const std::array bad{Point2{}, Point2{}, Point2{Limits::infinity(), 0}};
    EXPECT_THROW((void)nearest_on_path(Point2{}, bad), std::invalid_argument);
    EXPECT_THROW((void)nearest_on_path(Point2{Limits::quiet_NaN(), 0}, {}), std::invalid_argument);
}

} // namespace
