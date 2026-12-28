#include <didpix/scene/cloud.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>

namespace didpix::scene {

TEST(Cloud, OverlappingSweepsPreserveEverySource) {
    std::array<geo::Point3, 3> a{{{1.1, 0, 0}, {1.2, 0, 0}, {4.5, 0, 0}}};
    std::array<geo::Point3, 2> b{{{100, 0, 0}, {1250, 0, 0}}};
    Attributes first({7, 8, 2}, 3, {}, {9, 2, 7}), second({7, 8, 1}, 2, {}, {42, 43});
    std::array sweeps{Sweep{a, first, geo::Pose({1}, {3})},
                      Sweep{b, second, geo::Pose({2, .001}, {3}, {}, {1, 0, 0})}};
    geo::Grid3 grid({6, 1, 1}, {}, {1, 1, 1});
    Preview preview(sweeps, grid, 5);
    ASSERT_EQ(preview.size(), 3u);
    ASSERT_EQ(preview.members(0).size(), 3u);
    EXPECT_EQ(preview.members(0)[0].ref, (Ref{{7, 8, 1}, 42}));
    EXPECT_EQ(preview.members(0)[1].ref.index, 2u);
    EXPECT_EQ(preview.members(0)[2].row, 0u);
    EXPECT_EQ(preview.cell(2).x, 4u);
    auto labels = preview.clusters(mask::Connectivity::six, {2, 2});
    EXPECT_EQ(labels.groups().size(), 2u);
    EXPECT_EQ(labels.at({1, 0, 0}), labels.at({2, 0, 0}));
    EXPECT_NE(labels.at({1, 0, 0}), labels.at({4, 0, 0}));
    EXPECT_THROW(Preview(sweeps, grid, 4), std::length_error);
    EXPECT_THROW((void)preview.clusters(mask::Connectivity::six, {1, 2}), std::length_error);
}

TEST(Cloud, SeparateMissingNonfiniteFilteredAndOutside) {
    std::array<geo::Point3, 5> p{{{0, 0, 0},
                                  {0, 0, 0},
                                  {0, 0, std::numeric_limits<double>::quiet_NaN()},
                                  {0, 0, 0},
                                  {2, 2, 2}}};
    Attributes table({1, 2, 3}, 5);
    std::uint8_t valid[]{1, 0, 1, 1, 1}, selected[]{1, 1, 1, 0, 1};
    std::array sources{Sweep{p, table, geo::Pose({1}, {2}), valid, selected}};
    geo::Grid3 region({1, 1, 1}, {}, {2, 2, 2});
    auto c = scan(sources, &region, [](auto items) {
        EXPECT_EQ(items.size(), 1u);
        EXPECT_EQ(items[0].ref.index, 0u);
    });
    EXPECT_EQ(c.kept, 1u);
    EXPECT_EQ(c.nonfinite, 1u);
    EXPECT_EQ(c.missing, 1u);
    EXPECT_EQ(c.filtered, 1u);
    EXPECT_EQ(c.outside, 1u);
}

TEST(Cloud, BoundedBlocksAndCancellation) {
    std::vector<geo::Point3> points(65539);
    Attributes table({}, points.size());
    std::array sources{Sweep{points, table, geo::Pose({1}, {1})}};
    std::size_t n = 0;
    auto c = scan(sources, nullptr, [&](auto rows) {
        EXPECT_LE(rows.size(), 256u);
        EXPECT_EQ(rows.front().row, n);
        n += rows.size();
    });
    EXPECT_EQ(n, points.size());
    EXPECT_EQ(c.kept, n);
    std::stop_source stop;
    EXPECT_THROW((void)scan(
                     sources, nullptr, [&](auto) { stop.request_stop(); }, stop.get_token()),
                 std::runtime_error);
}

} // namespace didpix::scene
