#include <didpix/geo/frames.hpp>
#include <gtest/gtest.h>
#include <numbers>
#include <limits>

namespace {

using namespace didpix::geo;

void near(Vec3 a, Vec3 b) {
    EXPECT_NEAR(a.x, b.x, 1e-11);
    EXPECT_NEAR(a.y, b.y, 1e-11);
    EXPECT_NEAR(a.z, b.z, 1e-11);
}

const Frame lidar{1, .001}, rig{2}, cam{3};

TEST(Rotation, OrthonormalColumnsAndHalfTurns) {
    near(basis({0, 1, 0}, {-1, 0, 0}, {0, 0, 1}).x_axis(), {0, 1, 0});
    near(basis({-1, 0, 0}, {0, 1, 0}, {0, 0, -1}).z_axis(), {0, 0, -1});
    EXPECT_THROW((void)basis({1, 0, 0}, {0, 1, 0}, {0, 0, -1}), std::invalid_argument);
    EXPECT_THROW((void)axis_angle({}, 1), std::invalid_argument);
    EXPECT_THROW((void)Rotation(0, 0, 0, 0), std::invalid_argument);
    near(slerp({1, 0, 0, 0}, {-1, 0, 0, 0}, .5).y_axis(), {0, 1, 0});
}

TEST(Pose, KnownLidarRigCameraChain) {
    Pose a{lidar, rig, {}, {1, 0, 0}},
        b{rig, cam, axis_angle({0, 0, 1}, std::numbers::pi / 2), {0, 2, 3}};
    auto p = then(a, b);
    near(p.apply({2000, 1000, 0}) - Point3{}, {-1, 5, 3});
    near(p.displacement({2000, 1000, 0}), {-1, 2, 0});
    near(inverse(p).apply({-1, 5, 3}) - Point3{}, {2000, 1000, 0});
    EXPECT_THROW((void)then(b, a), std::invalid_argument);
    EXPECT_THROW((void)then(a, Pose({2, .01}, cam)), std::invalid_argument);
}

TEST(Pose, HandAndBatch) {
    Pose p{{4, 1, Hand::left}, rig};
    Point3 input[]{{3, 1, 5}, {0, 0, -1}}, output[2];
    p.apply(input, output);
    EXPECT_EQ(output[0], (Point3{3, 1, -5}));
    EXPECT_EQ(output[1].z, 1);
    EXPECT_THROW(p.apply(input, input), std::invalid_argument);
    EXPECT_THROW((void)Pose({2, 0}, rig), std::invalid_argument);
}

TEST(Pose, InterpolationRequiresComparableFramesAndTimes) {
    Pose a{rig, cam}, b{rig, cam, {0, 0, 0, 1}, {2, 4, 0}};
    auto mid = interpolate(a, b, 10, 20, 15);
    near(mid.apply({1, 0, 0}) - Point3{}, {1, 3, 0});
    EXPECT_THROW((void)interpolate(a, b, 10, 20, 21), std::invalid_argument);
    EXPECT_THROW((void)interpolate(a, inverse(b), 10, 20, 15), std::invalid_argument);
}

TEST(Pose, DestinationScaleKeepsHandednessAndOverflowChecks) {
    const Pose meters(lidar, {5, 1, Hand::left}, {}, {1, 0, 1});
    const Pose centimeters(lidar, {5, .01, Hand::left}, {}, {1, 0, 1});
    EXPECT_EQ(meters.apply({1000, 0, 2000}), (Point3{2, 0, -3}));
    EXPECT_EQ(centimeters.apply({1000, 0, 2000}), (Point3{200, 0, -300}));
    const auto max = std::numeric_limits<double>::max();
    const Pose shifted(rig, cam, {}, {max, 0, 0});
    EXPECT_THROW((void)shifted.apply({max, 0, 0}), std::range_error);
    const Pose scaled(rig, {7, .01});
    EXPECT_THROW((void)scaled.apply({0, 0, max}), std::range_error);
}

} // namespace
