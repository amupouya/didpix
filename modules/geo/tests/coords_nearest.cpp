#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Nearest, SkipsMissingRowsAndKeepsFirstTie) {
    const std::array candidates{Point2{Limits::quiet_NaN(), 0}, Point2{3, 4}, Point2{-3, 4}};
    const std::array<std::uint8_t, 3> mask{0, 1, 1};
    const auto hit = nearest(Point2{}, candidates, mask);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->index, 1u);
    EXPECT_EQ(hit->distance, 5);
}

TEST(Nearest, ZChangesWinnerAndDuplicatesKeepFirstIndex) {
    const std::array candidates{Point3{0, 0, 9}, Point3{2, 0, 0}, Point3{2, 0, 0}};
    const auto hit = nearest(Point3{}, candidates);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->index, 1u);
    EXPECT_EQ(hit->distance, 2);
    const auto exact = nearest(Point3{2, 0, 0}, candidates);
    ASSERT_TRUE(exact);
    EXPECT_EQ(exact->index, 1u);
    EXPECT_EQ(exact->distance, 0);
}

TEST(Nearest, EmptyAndAllMissingHaveNoResult) {
    EXPECT_FALSE(nearest(Point2{}, {}));
    const std::array<std::uint8_t, 1> mask{0};
    EXPECT_FALSE(nearest(Point3{}, std::array{Point3{0, Limits::infinity(), 0}}, mask));
}

TEST(Nearest, TinyAndHugeDistancesRemainDistinct) {
    // Squaring these distances directly would produce two zeros or two infinities.
    for (double unit : {1e-200, 1e200}) {
        const std::array candidates{Point2{6 * unit, 0}, Point2{3 * unit, 4 * unit}};
        const auto hit = nearest(Point2{}, candidates);
        ASSERT_TRUE(hit);
        EXPECT_EQ(hit->index, 1u);
        EXPECT_DOUBLE_EQ(hit->distance, 5 * unit);
    }
}

TEST(Nearest, RejectsInvalidRowsAfterExactMatch) {
    const Point2 bad{Limits::infinity(), 1};
    const std::array candidates{Point2{}, bad};
    EXPECT_THROW((void)nearest(bad, {}), std::invalid_argument);
    EXPECT_THROW((void)nearest(Point2{}, candidates), std::invalid_argument);
    const std::array<std::uint8_t, 2> mask{1, 2};
    EXPECT_THROW((void)nearest(Point2{}, candidates, mask), std::invalid_argument);
}

TEST(Nearest, OverflowOnlyFailsWhenNoFiniteDistanceCanWin) {
    const double top = Limits::max();
    const Point3 query{-top, 0, 0};
    const std::array candidates{Point3{top, 0, 0}, Point3{0, 0, 0}, Point3{top, top, 0}};
    const auto hit = nearest(query, candidates);
    ASSERT_TRUE(hit);
    EXPECT_EQ(hit->index, 1u);
    EXPECT_EQ(hit->distance, top);
    const std::array<std::uint8_t, 3> mask{1, 0, 1};
    EXPECT_THROW((void)nearest(query, candidates, mask), std::range_error);
}

TEST(Nearest, SlicedCandidatesPreserveGlobalIndexAcrossTies) {
    const std::array candidates{Point2{},      Point2{5, 0}, Point2{4, 0}, Point2{1, 1},
                                Point2{-1, 1}, Point2{0, 3}, Point2{3, 4}};
    const std::array<std::uint8_t, 7> mask{0, 0, 1, 1, 1, 1, 1};
    const auto full = nearest(Point2{}, candidates, mask);
    ASSERT_TRUE(full);
    EXPECT_EQ(full->index, 3u);
    EXPECT_NEAR(full->distance, 1.4142135623730951, 1e-15);
    std::optional<Nearest> best;
    for (std::size_t offset = 0; offset < candidates.size(); offset += 2) {
        const auto count = std::min<std::size_t>(2, candidates.size() - offset);
        const auto tile = nearest(Point2{}, std::span(candidates).subspan(offset, count),
                                  std::span(mask).subspan(offset, count));
        if (tile && (!best || tile->distance < best->distance)) {
            best = Nearest{offset + tile->index, tile->distance};
        }
    }
    ASSERT_TRUE(best);
    EXPECT_EQ(best->index, full->index);
    EXPECT_EQ(best->distance, full->distance);
}

} // namespace
