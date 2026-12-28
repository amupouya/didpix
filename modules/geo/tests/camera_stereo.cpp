#include <didpix/geo/camera.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;
const Camera c{400, 400, 320, 240};
const Pose stereo{{1}, {2}, {}, {-.2, 0, 0}};

TEST(Depth, UnitScaleMissingAndDisparity) {
    EXPECT_EQ(metric_depth(4000, .001), 4);
    EXPECT_EQ(metric_depth(4, 1), 4);
    EXPECT_FALSE(metric_depth(0, 1));
    EXPECT_FALSE(metric_depth(NAN, 1));
    EXPECT_FALSE(metric_depth(10, 1, false));
    EXPECT_THROW((void)metric_depth(1, 0), std::invalid_argument);
    EXPECT_EQ(depth_from_disparity(20, 400, .2), 4);
    EXPECT_EQ(disparity_from_depth(4, 400, .2), 20);
    EXPECT_FALSE(depth_from_disparity(0, 400, .2));
    EXPECT_THROW((void)depth_from_disparity(1, 10, 0), std::invalid_argument);
}

TEST(Stereo, KnownBaselineTriangulationAndResidual) {
    auto p = triangulate(c, {420, 240}, c, {400, 240}, stereo);
    ASSERT_TRUE(p);
    EXPECT_NEAR(p->left.x, 1, 1e-12);
    EXPECT_NEAR(p->left.z, 4, 1e-12);
    EXPECT_NEAR(p->ray_gap_m, 0, 1e-12);
    auto q = reproject(c, {420, 240}, 4, stereo, c);
    ASSERT_TRUE(q);
    EXPECT_NEAR(q->x, 400, 1e-12);
    EXPECT_FALSE(triangulate(c, {420, 240}, c, {420, 240}, stereo));
    EXPECT_FALSE(triangulate(c, {400, 240}, c, {420, 240}, stereo));
    EXPECT_THROW((void)rectify(Pose({1}, {2})), std::invalid_argument);
    EXPECT_THROW((void)rectify(Pose({1, .001}, {2})), std::invalid_argument);
}

TEST(Stereo, ObliqueBaselineAndRotatedRightCamera) {
    const auto r = axis_angle({0, 1, 0}, .2);
    Pose p{{1}, {2}, r, r.apply({-.3, -.4, 0})};
    auto pair = rectify(p);
    EXPECT_NEAR(pair.baseline_m, .5, 1e-12);
    auto b = c.project(p.apply({0, 0, 5}));
    ASSERT_TRUE(b);
    auto a1 = rectify_pixel(c, {320, 240}, pair.left, c), b1 = rectify_pixel(c, *b, pair.right, c);
    ASSERT_TRUE(a1 && b1);
    EXPECT_NEAR(a1->y, b1->y, 1e-10);
    // The bisector tilts by 0.1 rad. Its component normal to the baseline
    // is 0.8 of the horizontal tilt. Disparity uses rectified optical depth.
    const double rectified_z = 5 / std::hypot(1., .8 * std::tan(.1));
    EXPECT_NEAR(a1->x - b1->x, 400 * .5 / rectified_z, 1e-10);
}

} // namespace

TEST(Depth, RetainsSparseInputRows) {
    using namespace didpix::geo;
    Point2 px[]{{420, 240}, {0, 0}, {320, 240}, {0, 0}};
    double raw[]{4000, 0, 500, NAN};
    std::uint8_t valid[]{1, 1, 0, 1};
    std::optional<Point3> out[4];
    c.back_project(px, raw, .001, out, valid);
    ASSERT_TRUE(out[0]);
    EXPECT_NEAR(out[0]->x, 1, 1e-12);
    EXPECT_EQ(out[0]->z, 4);
    EXPECT_FALSE(out[1]);
    EXPECT_FALSE(out[2]);
    EXPECT_FALSE(out[3]);
}
