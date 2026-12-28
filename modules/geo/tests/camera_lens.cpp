#include <didpix/geo/camera.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace {

using namespace didpix::geo;

TEST(Lens, BrownRadialAndTangentialControl) {
    Camera c{500, 500, 0, 0, {Lens::brown, {.1, 0, .01, .02, 0}}};
    auto q = c.distort({1, 0});
    EXPECT_NEAR(q.x, 1.16, 1e-14);
    EXPECT_NEAR(q.y, .01, 1e-14);
    auto p = c.undistort({1.16, .01});
    EXPECT_NEAR(p.x, 1, 1e-12);
    EXPECT_NEAR(p.y, 0, 1e-12);
}

TEST(Lens, EquidistantAndPolynomialFisheye) {
    Camera c{1, 1, 0, 0, {Lens::fisheye, {}}};
    const auto a = std::numbers::pi / 4;
    EXPECT_NEAR(c.distort({1, 0}).x, a, 1e-15);
    EXPECT_NEAR(c.undistort({0, a}).y, 1, 1e-14);
    EXPECT_EQ(c.distort({0, 0}), Point2{});
    EXPECT_THROW((void)c.undistort({2, 0}), std::domain_error);
    Camera k{1, 1, 0, 0, {Lens::fisheye, {.1}}};
    EXPECT_NEAR(k.undistort({a + .1 * a * a * a, 0}).x, 1, 1e-12);
    EXPECT_THROW((void)Camera(1, 1, 0, 0, {Lens::pinhole, {.1}}), std::invalid_argument);
}

TEST(Projection, ControlPointsResizeAndVisibility) {
    Camera c{400, 600, 320, 240};
    Point3 in[]{{1, -1, 4}, {2, 2, 0}, {1, 1, -1}};
    std::optional<Point2> out[3];
    c.project(in, out);
    ASSERT_TRUE(out[0]);
    EXPECT_EQ(*out[0], (Point2{420, 90}));
    EXPECT_FALSE(out[1]);
    EXPECT_FALSE(out[2]);
    auto r = c.residual(in[0], {417, 94});
    ASSERT_TRUE(r);
    EXPECT_EQ(*r, (Vec2{3, -4}));
    const auto adjusted = c.transformed(then(crop({20, 10}), resize({600, 400}, {300, 200})));
    auto px = adjusted.project(in[0]);
    ASSERT_TRUE(px);
    EXPECT_NEAR(px->x, 200, 1e-12);
    EXPECT_NEAR(px->y, 40, 1e-12);
    EXPECT_THROW((void)c.back_project({}, 0), std::invalid_argument);
    EXPECT_THROW((void)Camera(-1, 1, 0, 0), std::invalid_argument);
}

} // namespace
