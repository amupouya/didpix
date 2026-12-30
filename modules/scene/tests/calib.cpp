#include <didpix/scene/calib.hpp>
#include <gtest/gtest.h>
#include <array>
#include <cmath>
#include <limits>

namespace didpix::scene {

TEST(Calib, VersionsGapsAndMetricChain) {
    Sensor laser{8, 1, Kind::lidar, {1, .001}}, cam{8, 2, Kind::camera, {2}};
    geo::Pose left(laser.frame, {5}, {}, {2, 0, 0}), right(cam.frame, {5}, {}, {.5, 0, 0});
    History h(laser, {{2, 0, 10, 20, left}, {1, 0, 0, 10, left}});
    History camera(cam, {{3, 0, 0, 25, right, Optics{geo::Camera(100, 100, 8, 7), {16, 14}}}});
    ASSERT_NE(h.at(0, 10), nullptr);
    EXPECT_EQ(h.at(0, 10)->version, 2u);
    EXPECT_FALSE(h.at(0, 20));
    EXPECT_FALSE(h.at(0, 9, 2));
    EXPECT_FALSE(h.at(1, 8));
    auto link = align(h, {1, 5}, camera, {2, 5});
    ASSERT_TRUE(link);
    EXPECT_DOUBLE_EQ(link->pose.apply({1000, 0, 0}).x, 2.5);
    EXPECT_EQ(link->from_version, 1u);
    EXPECT_FALSE(align(h, {1, 5, 0, true, 9}, camera, {2, 5}));
    EXPECT_THROW(History(laser, {{1, 0, 0, 11, left}, {2, 0, 10, 20, left}}),
                 std::invalid_argument);
    EXPECT_THROW(History(cam, {{1, 0, 0, 11, left}}), std::invalid_argument);
}

TEST(Calib, MovingRigAtLargeEpoch) {
    constexpr Time t = 1700000000000000000;
    geo::Pose a({2}, {3}), b({2}, {3}, {}, {8, 0, 0});
    Trajectory motion(9, {{0, t + 8, b}, {0, t, a}, {1, t + 10, a}});
    EXPECT_FALSE(motion.at(0, t + 1, 7));
    EXPECT_FALSE(motion.at(0, t + 9, 100));
    EXPECT_EQ(motion.at(0, t + 8, 0)->translation().x, 8);
    ASSERT_TRUE(motion.at(0, t + 3, 8));
    EXPECT_DOUBLE_EQ(motion.at(0, t + 3, 8)->translation().x, 3);
    History h({9, 1, Kind::camera, {1}}, {{1, 0, t, t + 9, geo::Pose({1}, {2})}});
    auto link = align(h, {1, t + 2}, h, {2, t + 6}, &motion, 8);
    ASSERT_TRUE(link);
    EXPECT_EQ(link->pose.translation().x, -4);
    EXPECT_THROW(Trajectory(9, {{0, t, a}, {0, t, b}}), std::invalid_argument);
}

TEST(Calib, PixelTransformAndVisibility) {
    Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    auto out = lens.transformed(
        geo::then(geo::crop({1, 1}), geo::resize({8, 6}, {16, 12}, geo::Pixels::centers)),
        {16, 12});
    std::array<geo::Point3, 5> pts{{{0, 0, 1},
                                    {0, 0, -1},
                                    {10, 0, 1},
                                    {0, 0, 1},
                                    {0, 0, std::numeric_limits<double>::quiet_NaN()}}};
    std::array<Projection, 5> results;
    project(out, geo::Pose({1}, {2}), pts, results, std::array<std::uint8_t, 5>{1, 1, 1, 0, 1});
    ASSERT_TRUE(results[0].pixel);
    EXPECT_EQ(*results[0].pixel, (geo::Point2{6.5, 4.5}));
    EXPECT_EQ(results[1].status, Sight::behind);
    EXPECT_EQ(results[2].status, Sight::outside);
    EXPECT_EQ(results[3].status, Sight::missing);
    EXPECT_EQ(results[4].status, Sight::nonfinite);
}

TEST(Calib, SignedCameraDepthAndInvalidEvidence) {
    Optics lens{geo::Camera(10, 10, 4, 3), {10, 8}};
    const geo::Pose pose({1, .001}, {2}, {}, {0, 0, 1});
    const Projector project_point(lens, pose);
    lens.size = {0, 0};
    EXPECT_THROW((void)Projector(lens, pose), std::invalid_argument);
    const auto center = project_point({0, 0, 2000});
    EXPECT_EQ(center.image.pixel, (geo::Point2{4, 3}));
    EXPECT_DOUBLE_EQ(center.depth_m, 3);
    const auto behind = project_point({0, 0, -2000});
    EXPECT_EQ(behind.image.status, Sight::behind);
    EXPECT_DOUBLE_EQ(behind.depth_m, -1);
    const auto outside = project_point({5000, 0, 1000});
    EXPECT_EQ(outside.image.status, Sight::outside);
    EXPECT_DOUBLE_EQ(outside.depth_m, 2);
    const auto invalid = project_point({0, 0, NAN});
    EXPECT_EQ(invalid.image.status, Sight::nonfinite);
    EXPECT_TRUE(std::isnan(invalid.depth_m));
}

} // namespace didpix::scene
