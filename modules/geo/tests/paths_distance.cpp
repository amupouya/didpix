#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Distance, SkewInteriorAndBoundaryMinima) {
    const Segment3 a{{-1, 0, 0}, {1, 0, 0}}, b{{0, -1, 2}, {0, 1, 2}};
    const auto hit = distance(a, b);
    EXPECT_EQ(hit.distance, 2);
    EXPECT_EQ(hit.t, 0.5);
    EXPECT_EQ(hit.u, 0.5);
    EXPECT_EQ(hit.first, (Point3{0, 0, 0}));
    EXPECT_EQ(hit.second, (Point3{0, 0, 2}));
    const auto end = distance(a, {{4, 0, 4}, {4, 3, 4}});
    EXPECT_EQ(end.t, 1);
    EXPECT_EQ(end.u, 0);
    EXPECT_EQ(end.distance, 5);
}

TEST(Distance, ParallelTiesAndReversedOverlap) {
    const Segment2 a{{0, 0}, {4, 0}};
    const auto parallel = distance(a, {{3, 2}, {1, 2}});
    EXPECT_EQ(parallel.t, 0.25);
    EXPECT_EQ(parallel.u, 1);
    EXPECT_EQ(parallel.distance, 2);
    const auto overlap = distance(a, {{3, 0}, {1, 0}});
    EXPECT_EQ(overlap.distance, 0);
    EXPECT_EQ(overlap.t, 0.25);
    EXPECT_EQ(overlap.u, 1);
}

TEST(Distance, PointSegmentsAndBatchErrors) {
    const std::array a{Segment2{}, Segment2{{0, 1}, {4, 1}}},
        b{Segment2{{3, 4}, {3, 4}}, Segment2{{2, 0}, {2, 2}}};
    std::array<SegmentDistance<Point2>, 2> out{};
    distance(a, b, out);
    EXPECT_EQ(out[0].distance, 5);
    EXPECT_EQ(out[0].t, 0);
    EXPECT_EQ(out[0].u, 0);
    EXPECT_EQ(out[1].distance, 0);
    EXPECT_THROW(distance(a, b, std::span(out).first(1)), std::invalid_argument);
    const double m = Limits::max();
    EXPECT_THROW((void)distance(Segment3{{-m, 0, 0}, {-m, 0, 0}}, Segment3{{m, 0, 0}, {m, 0, 0}}),
                 std::range_error);
}

TEST(Distance, SpatialAlignedQueriesUseAllCoordinates) {
    const std::array a{Segment3{{0, 0, 0}, {0, 0, 4}}}, b{Segment3{{-1, 0, 2}, {1, 0, 2}}};
    const std::array points{Point3{1, 0, 6}};
    std::array<Projection<Point3>, 1> feet{};
    project_line(a, points, feet);
    EXPECT_EQ(feet[0].t, 1.5);
    project(a, points, feet);
    EXPECT_EQ(feet[0].t, 1);
    std::array<Intersection<Point3>, 1> common{};
    intersect(a, b, common);
    EXPECT_EQ(common[0].kind, HitKind::point);
    EXPECT_EQ(common[0].first.point, (Point3{0, 0, 2}));
    std::array<SegmentDistance<Point3>, 1> out{};
    distance(a, b, out);
    EXPECT_EQ(out[0].distance, 0);
    EXPECT_EQ(out[0].u, 0.5);
}

} // namespace
