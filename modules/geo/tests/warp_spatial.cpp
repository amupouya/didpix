#include <didpix/geo/warp.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;

TEST(WarpSpatial, ReflectedMillimetersPreserveAllEightPhysicalCorners) {
    Pose pose({1, .001, Hand::left}, {2, 1}, axis_angle({1, 2, 3}, .77), {4, 5, 6});
    Cuboid a[]{{{1000, 2000, -1000}, {2000, 3000, 4000}, axis_angle({1, 0, 1}, .5)},
               {{}, {1000, 1000, 1000}}};
    Cuboid b[2];
    warp(pose, a, b);
    EXPECT_NEAR(volume(b[0]), 24, 1e-12);
    EXPECT_EQ(b[1].center, (Point3{4, 5, 6}));
    const auto source = corners(a[0]), result = corners(b[0]);
    for (unsigned i = 0; i < 8; ++i) {
        EXPECT_LT(distance(pose.apply(source[i]), result[i ^ 4]), 1e-13);
    }
    EXPECT_THROW(warp(pose, a, a), std::invalid_argument);
    EXPECT_THROW((void)warp(pose, Cuboid{}), std::invalid_argument);
}

TEST(WarpSpatial, SegmentTranslationAndScale) {
    Pose pose({1, .01}, {2, 1}, {}, {2, 3, 4});
    auto s = warp(pose, Segment3{{0, 0, 0}, {100, 200, -50}});
    EXPECT_EQ(s.a, (Point3{2, 3, 4}));
    EXPECT_EQ(s.b, (Point3{3, 5, 3.5}));
}

} // namespace
