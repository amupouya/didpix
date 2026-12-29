#include <didpix/eval/pose.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Pose, VisibleMissingAndOccludedLandmarks) {
    using J = Joint<geo::Point2>;
    std::array rows{J{5, {0, 0}, geo::Point2{3, 4}}, J{8, {1, 2}, {}},
                    J{3, {1, 2}, geo::Point2{1, 2}, Visibility::occluded}};
    auto r = landmarks(rows, 5);
    EXPECT_EQ(r.mean_distance.value, 5);
    EXPECT_EQ(r.pck.value, .5);
    EXPECT_EQ(r.worst, 5u);
    EXPECT_DOUBLE_EQ(*landmarks(rows, 5, true).pck.value, 2. / 3);
    rows[1].id = 5;
    EXPECT_THROW((void)landmarks(rows, 1), std::invalid_argument);
}

TEST(Pose, MetricJointAndQuarterTurn) {
    std::array points{Joint<geo::Point3>{7, {0, 0, 0}, geo::Point3{0, 0, 100}}};
    EXPECT_EQ(landmarks(points, {1, .01}, 1).report.mean_distance.value, 1);
    geo::Pose a({1}, {2}, geo::axis_angle({0, 0, 1}, 1.5707963267948966), {3, 4, 0}), b({1}, {2});
    auto r = residual(a, b);
    EXPECT_EQ(r.meters, 5);
    EXPECT_NEAR(r.radians, 1.5707963267948966, 1e-12);
    EXPECT_THROW((void)residual(a, geo::inverse(b)), std::invalid_argument);
}
} // namespace didpix::eval
