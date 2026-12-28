#include <didpix/raster/audit.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix;
using raster::audit;
using raster::Topology;

geo::Ring box(double l, double t, double r, double b) {
    return {{l, t}, {r, t}, {r, b}, {l, b}};
}

TEST(Audit, FractionalErrorsAndClippingAreIndependent) {
    // Inside the view the source covers 1.75 units, the actual two cells
    // cover 2, and the intersection measures 1.75 * .75.
    geo::Polys p{{box(-.5, .25, 1.75, 1.25), {}}};
    const mask::Runs actual({4, 3}, {{0, 0, 0, 2}, {0, 2, 0, 4}});
    auto report = audit(p, actual, mask::rect(0, 0, 2, 2), {1, 4});
    EXPECT_DOUBLE_EQ(report.clipped_area, .5);
    EXPECT_DOUBLE_EQ(report.missing_area, .4375);
    EXPECT_DOUBLE_EQ(report.added_area, .6875);
    EXPECT_EQ(report.source, (Topology{1, 0}));
    EXPECT_EQ(report.visible, report.source);
    EXPECT_EQ(report.sampled, report.source);
}

TEST(Audit, ClippingSplitsShellAndSamplingDeletesOneIsland) {
    geo::Polys p{{box(0, 0, 5, 5), {box(1, 1, 4, 4)}}};
    const mask::Runs r({6, 6, 2}, {{0, 2, 4, 5}, {1, 2, 0, 1}, {1, 3, 0, 1}});
    const auto tiles = mask::partition(r, {2, 3, 1}, {3, 3});
    auto report = audit(p, tiles, {{0, 2, 1}, {5, 4, 2}}, {2, 4, 2});
    EXPECT_EQ(report.source, (Topology{1, 1}));
    EXPECT_EQ(report.visible, (Topology{2, 0}));
    EXPECT_EQ(report.sampled, (Topology{1, 0}));
    EXPECT_EQ(report.clipped_area, 12);
    EXPECT_EQ(report.missing_area, 2);
    EXPECT_EQ(report.added_area, 0);
}

TEST(Audit, FilledHoleAndEqualAreaDisplacement) {
    const std::uint8_t bytes[]{1, 1, 1, 1, 1, 1, 1, 1, 1};
    const auto full = mask::dense(bytes, {3, 3});
    geo::Polys p{{box(0, 0, 3, 3), {box(1, 1, 2, 2)}}};
    const auto r = audit(p, full, mask::rect(0, 0, 3, 3), {3, 4});
    EXPECT_EQ(r.added_area, 1);
    EXPECT_EQ(r.missing_area, 0);
    EXPECT_EQ(r.visible.holes, 1u);
    EXPECT_EQ(r.sampled.holes, 0u);
    geo::Polys single{{box(0, 0, 1, 1), {}}};
    const auto shift =
        audit(single, mask::Runs({2, 1}, {{0, 0, 1, 2}}), mask::rect(0, 0, 2, 1), {1, 4});
    EXPECT_EQ(shift.missing_area, 1);
    EXPECT_EQ(shift.added_area, 1);
}

TEST(Audit, EmptyAndExactRegions) {
    geo::Polys p{{box(2, 1, 4, 2), {}}};
    const mask::Runs r({5, 5}, {{0, 1, 2, 4}});
    const auto w = mask::full(r.shape());
    auto exact = audit(p, r, w, {1, 4});
    EXPECT_EQ(exact.clipped_area + exact.missing_area + exact.added_area, 0);
    EXPECT_EQ(audit({}, r, w, {1, 4}).added_area, 2);
    EXPECT_EQ(audit(p, mask::Runs(r.shape()), w, {}).missing_area, 2);
    auto none = audit(p, r, mask::rect(2, 0, 2, 5), {});
    EXPECT_EQ(none.clipped_area, 2);
    EXPECT_EQ(none.missing_area + none.added_area, 0);
    EXPECT_EQ(none.visible, (Topology{}));
}

TEST(Audit, PreservesSmallLossBesideVeryLargeClippedArea) {
    const double extent = 1.e10;
    geo::Polys p{{box(-extent, -extent, extent, extent), {}}};
    const auto report =
        audit(p, mask::Runs({2, 1}, {{0, 0, 0, 1}}), mask::rect(0, 0, 2, 1), {1, 4});
    EXPECT_EQ(report.missing_area, 1);
    EXPECT_EQ(report.added_area, 0);
    EXPECT_DOUBLE_EQ(report.clipped_area, 4 * extent * extent);
}

TEST(Audit, ErrorsPropagateWithoutRepair) {
    const mask::Runs r({3, 3}, {{0, 0, 0, 1}});
    const auto w = mask::full(r.shape());
    const geo::Polys bad{{{{0, 0}, {1, 1}, {0, 1}, {1, 0}}, {}}};
    EXPECT_THROW((void)audit(bad, r, w, {1, 4}), std::invalid_argument);
    EXPECT_THROW((void)audit({}, r, w, {1, 3}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)audit({}, r, w, {1, 4}, stop.get_token()), std::runtime_error);
}

} // namespace
