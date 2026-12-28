#include <didpix/geo/grid.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace {

using namespace didpix::geo;
const Grid3 grid{{4, 3, 2}, {-5, -2, 1}, {2, 1, .5}};

TEST(Grid, HalfOpenBoundariesAndNegativeOrigin) {
    Point3 q[]{{-5, -2, 1}, {-3, -1, 1.5}, {3, -1, 1}, {-5, -2, 2}, {-5.01, 0, 1}};
    std::optional<Cell> cells[5];
    grid.locate(q, cells);
    EXPECT_EQ(cells[0], (Cell{0, 0, 0}));
    EXPECT_EQ(cells[1], (Cell{1, 1, 1}));
    EXPECT_FALSE(cells[2]);
    EXPECT_FALSE(cells[3]);
    EXPECT_FALSE(cells[4]);
    EXPECT_EQ(grid.center({2, 1, 1}), (Point3{0, -.5, 1.75}));
    EXPECT_THROW((void)grid.locate({NAN, 0, 0}), std::invalid_argument);
}

TEST(Grid, RowMajorOrderAndLargeSparseIndices) {
    std::uint64_t i = 0;
    for (unsigned z = 0; z < 2; ++z) {
        for (unsigned y = 0; y < 3; ++y) {
            for (unsigned x = 0; x < 4; ++x, ++i) {
                EXPECT_EQ(grid.linear({x, y, z}), i);
                EXPECT_EQ(grid.cell(i), (Cell{x, y, z}));
            }
        }
    }
    Grid3 large{{65536, 65536, 2}, {}, {1, 1, 1}};
    EXPECT_EQ(large.linear({0, 0, 1}), 1ULL << 32);
    EXPECT_THROW((void)grid.cell(24), std::out_of_range);
    EXPECT_THROW((void)Grid3({UINT32_MAX, UINT32_MAX, 2}, {}, {1, 1, 1}), std::overflow_error);
    EXPECT_THROW((void)Grid3({1, 1, 1}, {}, {0, 1, 1}), std::invalid_argument);
}

TEST(Grid, OrientedSectionsPreservePhysicalSpacing) {
    Grid3 g{{4, 3, 2}, {10, 20, 0}, {2, 1, 3}, axis_angle({0, 0, 1}, std::numbers::pi / 2)};
    auto s = g.section(Axis::z, 1);
    EXPECT_EQ(s.width, 4u);
    EXPECT_EQ(s.height, 3u);
    EXPECT_NEAR(s.origin.x, 9.5, 1e-12);
    EXPECT_NEAR(s.origin.y, 21, 1e-12);
    EXPECT_DOUBLE_EQ(s.origin.z, 4.5);
    EXPECT_NEAR(s.column.y, 2, 1e-12);
    EXPECT_NEAR(s.row.x, -1, 1e-12);
    EXPECT_EQ(g.locate({8.5, 25, 4.5}), (Cell{2, 1, 1}));
    EXPECT_EQ(g.section(Axis::x, 1).width, 3u);
    EXPECT_EQ(g.section(Axis::y, 1).height, 2u);
    EXPECT_THROW((void)g.section(Axis::x, 4), std::out_of_range);
}

} // namespace
