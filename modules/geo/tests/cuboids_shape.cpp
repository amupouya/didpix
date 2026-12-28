#include <didpix/geo/cuboids.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace {

using namespace didpix::geo;

TEST(Cuboid, FullExtentsBoundaryAndBatch) {
    Cuboid a{{1, 2, 3}, {4, 6, 8}};
    EXPECT_EQ(volume(a), 192);
    EXPECT_EQ(surface_area(a), 208);
    EXPECT_EQ(corners(a)[0], (Point3{-1, -1, -1}));
    EXPECT_EQ(corners(a)[7], (Point3{3, 5, 7}));
    Point3 p[]{{1, 2, 3}, {3, 2, 3}, {1, 2, 7.1}};
    Location out[3];
    locate(a, p, out);
    EXPECT_EQ(out[0], Location::inside);
    EXPECT_EQ(out[1], Location::boundary);
    EXPECT_EQ(out[2], Location::outside);
    EXPECT_FALSE(contains(a, p[1]));
    EXPECT_TRUE(covers(a, p[1]));
    EXPECT_THROW(locate(a, p, {}), std::invalid_argument);
    EXPECT_THROW((void)volume(Cuboid{{}, {1, 0, 1}}), std::invalid_argument);
    EXPECT_THROW((void)corners(Cuboid{{}, {NAN, 1, 1}}), std::invalid_argument);
    EXPECT_THROW((void)volume(Cuboid{{}, {1e300, 1e300, 1}}), std::range_error);
}

TEST(Cuboid, TiltChangesBothFootprintAndMembership) {
    const Cuboid a{{}, {2, 4, 8}, axis_angle({1, 0, 0}, std::numbers::pi / 4)};
    EXPECT_TRUE(contains(a, {0, -2.5, 2.5}));
    EXPECT_FALSE(contains(a, {0, 2.5, 2.5}));
    EXPECT_TRUE(covers(a, a));
    EXPECT_FALSE(covers(a, Cuboid{{}, {2, 4, 8}}));
    EXPECT_NEAR(signed_area(footprint(a).shell), 12 * std::sqrt(2.), 1e-13);
}

TEST(Cuboid, GeneralProjectionMatchesSumOfProjectedFaces) {
    const auto r = axis_angle({1, 2, 3}, .77);
    const Cuboid a{{1, -4, 3}, {3, 5, 7}, r};
    const auto hull = footprint(a);
    EXPECT_EQ(hull.shell.size(), 6u);
    EXPECT_NEAR(signed_area(hull.shell),
                35 * std::abs(r.x_axis().z) + 21 * std::abs(r.y_axis().z) +
                    15 * std::abs(r.z_axis().z),
                1e-12);
}

} // namespace
