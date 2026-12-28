#include <didpix/geo/warp.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;

TEST(WarpPath, ProjectiveClippingUsesSourceParameters) {
    // x' = x / (1 + x) maps x = 1 to 1/2 and x = 2 to 2/3.
    Map2 m({1, 0, 0, 0, 1, 0, 1, 0, 1});
    Point2 path[]{{0, 0}, {3, 0}};
    PathClip<Point2> pieces[2];
    warp_clip(m, path, {.5, -1, 2. / 3, 1}, pieces);
    ASSERT_EQ(pieces[0].kind, HitKind::interval);
    EXPECT_NEAR(pieces[0].t0, 1. / 3, 1e-14);
    EXPECT_NEAR(pieces[0].t1, 2. / 3, 1e-14);
    EXPECT_EQ(pieces[0].first, (Point2{.5, 0}));
    EXPECT_EQ(pieces[1].kind, HitKind::empty);
}

TEST(WarpPath, GapsSeparateRunsWithoutConnectingAcrossInfinity) {
    Map2 m({0, 0, 1, 0, 1, 0, 1, 0, 0});
    Point2 path[]{{-2, 0}, {-1, 0}, {NAN, NAN}, {2, 0}};
    std::uint8_t mask[]{1, 1, 0, 1};
    PathClip<Point2> pieces[4];
    warp_clip(m, path, {-2, -2, 2, 2}, pieces, mask);
    EXPECT_EQ(pieces[0].kind, HitKind::interval);
    EXPECT_EQ(pieces[1].kind, HitKind::empty);
    EXPECT_EQ(pieces[2].kind, HitKind::empty);
    EXPECT_TRUE(pieces[3].isolated);
    EXPECT_EQ(pieces[3].first, (Point2{.5, 0}));
    path[2] = {1, 1};
    Point2 out[4];
    EXPECT_THROW(warp_path(m, path, out), std::domain_error);
    EXPECT_THROW(warp_path(m, path, path, mask), std::invalid_argument);
}

} // namespace
