#include <didpix/apps/annotator/brush.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Brush, NoHolesAcrossSparseEventsOrDepthSlices) {
    mask::Cell path[]{{7, 2}, {0, 2}};
    auto ink = stroke({8, 4}, path, {0});
    ASSERT_EQ(ink.spans().size(), 1u);
    EXPECT_EQ(ink.spans()[0], (mask::Run{0, 2, 0, 8}));
    EXPECT_THROW((void)stroke({8, 4}, path, {.radius = 0, .stamps = 7}), std::length_error);
    path[1] = {7, 2, 3};
    EXPECT_THROW((void)stroke({8, 4, 4}, path, {0}), std::invalid_argument);
    auto volume = stroke({8, 4, 4}, path, {0, mask::Brush::sphere});
    EXPECT_TRUE(volume.occupied({7, 2, 2}));
}

TEST(Brush, SelectedComponentAndInstanceOverlap) {
    mask::Runs m({8, 1}, {{0, 0, 0, 2}, {0, 0, 4, 7}});
    auto parts = split(m, {5, 0}, mask::Connectivity::four, {4, 2});
    EXPECT_EQ(parts.selected.spans()[0], (mask::Run{0, 0, 4, 7}));
    EXPECT_FALSE(parts.remaining.occupied({4, 0}));
    mask::Runs other({8, 1}, {{0, 0, 1, 5}});
    EXPECT_EQ(merge(m, other, 1), mask::Runs({8, 1}, {{0, 0, 0, 7}}));
    EXPECT_TRUE(other.occupied({1, 0}));
}

TEST(Brush, PolygonHoleStaysBackground) {
    geo::Polys p{{{{0, 0}, {6, 0}, {6, 6}, {0, 6}}, {{{1, 1}, {1, 3}, {3, 3}, {3, 1}}}}};
    auto m = fill(p, {6, 6}, mask::rect(0, 0, 6, 6), 8, 10);
    EXPECT_FALSE(m.occupied({1, 2}));
    EXPECT_TRUE(m.occupied({3, 2}));
}

} // namespace didpix::apps::annotator
