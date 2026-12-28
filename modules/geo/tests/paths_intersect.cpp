#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Intersect, ReversedOverlapAndEndpointContact) {
    const Segment2 a{{0, 0}, {4, 0}};
    const auto hit = intersect(a, {{3, 0}, {1, 0}});
    ASSERT_EQ(hit.kind, HitKind::interval);
    EXPECT_EQ(hit.first.t, 0.25);
    EXPECT_EQ(hit.last.t, 0.75);
    EXPECT_EQ(hit.first.u, 1);
    EXPECT_EQ(hit.last.u, 0);
    EXPECT_EQ(hit.first.point, (Point2{1, 0}));
    EXPECT_EQ(intersect(a, {{4, 0}, {4, 2}}).kind, HitKind::point);
    EXPECT_EQ(intersect(a, {{5, 0}, {7, 0}}).kind, HitKind::empty);
}

TEST(Intersect, ProperCrossingAndSpatialSkew) {
    const Segment3 a{{0, 0, 0}, {4, 0, 0}};
    const auto hit = intersect(a, {{1, 0, -2}, {1, 0, 2}});
    ASSERT_EQ(hit.kind, HitKind::point);
    EXPECT_EQ(hit.first.t, 0.25);
    EXPECT_EQ(hit.first.u, 0.5);
    EXPECT_EQ(hit.first.point, (Point3{1, 0, 0}));
    EXPECT_EQ(intersect(a, {{1, -1, 1}, {1, 1, 1}}).kind, HitKind::empty);
    EXPECT_EQ(intersect(a, {{1, 1, 0}, {2, 1, 0}}).kind, HitKind::empty);
}

TEST(Intersect, PointSegmentsAndAlignedRows) {
    const Segment2 a{{1, 1}, {1, 1}}, b{{0, 0}, {2, 2}};
    EXPECT_EQ(intersect(a, a).kind, HitKind::point);
    EXPECT_EQ(intersect(a, Segment2{}).kind, HitKind::empty);
    EXPECT_EQ(intersect(a, b).first.u, 0.5);
    const std::array first{a, b}, second{b, Segment2{{0, 2}, {2, 0}}};
    std::array<Intersection<Point2>, 2> out{};
    intersect(first, second, out);
    EXPECT_EQ(out[0].first.t, 0);
    EXPECT_EQ(out[1].first.point, (Point2{1, 1}));
    EXPECT_THROW(intersect(first, second, {}), std::invalid_argument);
    EXPECT_THROW((void)intersect(b, {{0, 0}, {0, Limits::infinity()}}), std::invalid_argument);
}

TEST(Intersect, NearCancellationPreservesCrossing) {
    const Segment2 a{{0, 0}, {134217728, 134217727}};
    const Segment2 b{{134217729, 134217728}, {-1, -1}};
    const auto hit = intersect(a, b);
    ASSERT_EQ(hit.kind, HitKind::point);
    EXPECT_EQ(hit.first.t, 0.5);
    EXPECT_EQ(hit.first.u, 0.5);
}

} // namespace
