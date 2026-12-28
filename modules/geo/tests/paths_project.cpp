#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Project, SupportingLineAndSegmentHaveDifferentDomains) {
    const Segment2 s{{0, 0}, {4, 0}};
    const auto line = project_line(s, {6, 3});
    EXPECT_EQ(line.point, (Point2{6, 0}));
    EXPECT_EQ(line.t, 1.5);
    EXPECT_EQ(line.distance, 3);
    const auto hit = project(s, {6, 3});
    EXPECT_EQ(hit.point, s.b);
    EXPECT_EQ(hit.t, 1);
    EXPECT_DOUBLE_EQ(hit.distance, std::sqrt(13.));
    EXPECT_EQ(project(s, {-5, 1}).point, s.a);
}

TEST(Project, SpatialAxisAndPointSegment) {
    const Segment3 z{{1, 2, -1}, {1, 2, 3}}, single{z.a, z.a};
    const auto hit = project(z, {4, 6, 0});
    EXPECT_EQ(hit.point, (Point3{1, 2, 0}));
    EXPECT_EQ(hit.t, 0.25);
    EXPECT_EQ(hit.distance, 5);
    EXPECT_EQ(project(single, z.b).t, 0);
    EXPECT_THROW((void)project_line(single, z.b), std::invalid_argument);
    EXPECT_THROW((void)project(z, {0, 0, Limits::quiet_NaN()}), std::invalid_argument);
}

TEST(Project, ScaledDotProductsAndAlignedBatches) {
    for (double unit : {1e200, 1e-200}) {
        const Segment2 s{{0, 0}, {2 * unit, 0}};
        EXPECT_EQ(project(s, {unit, unit}).t, 0.5);
    }
    const std::array segments{Segment2{{0, 0}, {0, 1}}};
    const std::array points{Point2{-1, 2}};
    std::array<Projection<Point2>, 1> out{};
    project(segments, points, out);
    EXPECT_EQ(out[0].t, 1);
    project_line(segments, points, out);
    EXPECT_EQ(out[0].t, 2);
    EXPECT_THROW(project(segments, points, {}), std::invalid_argument);
    EXPECT_THROW((void)project(Segment2{}, {Limits::max(), Limits::max()}), std::range_error);
}

} // namespace
