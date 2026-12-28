#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Clip, ExcursionSplitsPiecesWithOriginalParameters) {
    const std::array path{Point2{-1, 1}, Point2{3, 1}, Point2{3, 2}, Point2{-1, 2}};
    std::array<PathClip<Point2>, 4> out{};
    clip(path, {0, 0}, {2, 2}, out);
    for (auto i : {0, 2}) {
        ASSERT_EQ(out[i].kind, HitKind::interval);
        EXPECT_TRUE(out[i].starts_piece);
        EXPECT_EQ(out[i].t0, 0.25);
        EXPECT_EQ(out[i].t1, 0.75);
        const auto a = path[i], b = path[i + 1];
        EXPECT_EQ(out[i].first.x, a.x + (b.x - a.x) * out[i].t0);
        EXPECT_EQ(out[i].last.x, a.x + (b.x - a.x) * out[i].t1);
        EXPECT_EQ(out[i].first.y, a.y);
        EXPECT_EQ(out[i].last.y, b.y);
    }
    EXPECT_EQ(out[1].kind, HitKind::empty);
    EXPECT_EQ(out[3].kind, HitKind::empty);
}

TEST(Clip, TangencyRepeatsAndFaceContact) {
    const std::array path{Point2{-1, 1}, Point2{1, -1}, Point2{1, 1}, Point2{1, 1}, Point2{2, 1}};
    std::array<PathClip<Point2>, 5> out{};
    clip(path, {0, 0}, {2, 1}, out);
    EXPECT_EQ(out[0].kind, HitKind::point);
    EXPECT_EQ(out[0].first, Point2{});
    EXPECT_EQ(out[0].t0, 0.5);
    EXPECT_TRUE(out[1].starts_piece);
    EXPECT_EQ(out[2].kind, HitKind::point);
    EXPECT_EQ(out[2].t1, 0);
    EXPECT_FALSE(out[2].starts_piece);
    EXPECT_FALSE(out[3].starts_piece);
    EXPECT_EQ(out[3].last, path.back());
}

TEST(Clip, SpatialSlabAndSingletonAcrossGap) {
    const std::array path{Point3{1, 1, -1}, Point3{1, 1, 3}, Point3{0, Limits::quiet_NaN(), 0},
                          Point3{1, 1, 2}};
    const std::array<std::uint8_t, 4> mask{1, 1, 0, 1};
    std::array<PathClip<Point3>, 4> out{};
    clip(path, {0, 0, 0}, {2, 2, 2}, out, mask);
    EXPECT_EQ(out[0].first, (Point3{1, 1, 0}));
    EXPECT_EQ(out[0].last, (Point3{1, 1, 2}));
    EXPECT_EQ(out[0].t0, 0.25);
    EXPECT_EQ(out[0].t1, 0.75);
    EXPECT_EQ(out[2].kind, HitKind::empty);
    EXPECT_TRUE(out[3].isolated);
    EXPECT_TRUE(out[3].starts_piece);
    EXPECT_EQ(out[3].kind, HitKind::point);
}

TEST(Clip, BoundsSizesAndEmptyPaths) {
    const std::array path{Point2{}};
    std::array<PathClip<Point2>, 1> out{};
    EXPECT_THROW(clip(path, {2, 0}, {1, 1}, out), std::invalid_argument);
    EXPECT_THROW(clip(path, {0, 0}, {1, 1}, {}), std::invalid_argument);
    EXPECT_NO_THROW(clip(std::span<const Point2>{}, {0, 0}, {1, 1}, {}));
    clip(path, {0, 0}, {0, 0}, out);
    EXPECT_EQ(out[0].kind, HitKind::point);
    clip(path, {1, 1}, {2, 2}, out);
    EXPECT_EQ(out[0].kind, HitKind::empty);
}

TEST(Clip, InterpolatedCutsStayExactlyOnTheirDefiningFaces) {
    std::array<PathClip<Point2>, 2> out{};
    for (int a = -30; a < 0; ++a) {
        for (int b = 1; b <= 30; ++b) {
            const std::array path{Point2{double(a), 1}, Point2{double(b), 1}};
            clip(path, {0, 0}, {1, 1}, out);
            ASSERT_EQ(out[0].first.x, 0);
            ASSERT_EQ(out[0].last.x, 1);
            ASSERT_DOUBLE_EQ(out[0].t0, double(-a) / (b - a));
            ASSERT_DOUBLE_EQ(out[0].t1, double(1 - a) / (b - a));
        }
    }
    const std::array huge{Point2{-1e200, 0}, Point2{1e200, 0}};
    EXPECT_THROW(clip(huge, {0, 0}, {1, 1}, out), std::range_error);
}

TEST(Clip, NonDyadicCornerContactIsOneExactPosition) {
    const std::array path{Point2{-1, 1}, Point2{2, -2}};
    std::array<PathClip<Point2>, 2> out{};
    clip(path, {0, 0}, {1, 1}, out);
    ASSERT_EQ(out[0].kind, HitKind::point);
    EXPECT_EQ(out[0].first, Point2{});
    EXPECT_EQ(out[0].last, Point2{});
}

} // namespace
