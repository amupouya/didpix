#include <didpix/geo/mesh.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace {

using namespace didpix::geo;

TEST(Voxels, ClosedCellsAndTriangleSeparation) {
    Mesh m({{.1, .1, 1}, {1.6, .1, 1}, {.1, 1.6, 1}}, {{0, 1, 2}, {2, 1, 0}});
    Grid3 g({2, 2, 2}, {}, {1, 1, 1});
    auto cells = m.voxels(g, {100, 12});
    EXPECT_EQ(cells.size(), 12u);
    for (unsigned f : {0, 1}) {
        for (unsigned z : {0, 1}) {
            for (Cell c : {Cell{0, 0, z}, Cell{0, 1, z}, Cell{1, 0, z}}) {
                EXPECT_EQ(std::count(cells.begin(), cells.end(), FaceCell{f, c}), 1);
            }
        }
    }
    EXPECT_THROW((void)m.voxels(g, {100, 11}), std::length_error);
    EXPECT_THROW((void)m.voxels(g, {1, 100}), std::length_error);
    std::stop_source s;
    s.request_stop();
    EXPECT_THROW((void)m.voxels(g, {100, 100}, s.get_token()), std::runtime_error);
}

TEST(Voxels, SparseOrientedGridRejectsWholeBlocks) {
    Grid3 g({1000000, 1000000, 10}, {2, 4, 8}, {2, 3, .5}, Rotation{0, 0, 0, 1});
    Mesh m({{-2.5, -2.5, 8.6}, {-3, -2.5, 8.7}, {-2.5, -3, 8.8}}, {{0, 1, 2}});
    EXPECT_EQ(m.voxels(g, {128, 1}), (std::vector<FaceCell>{{0, {2, 2, 1}}}));
}

TEST(Voxels, ObliquePlaneCutsOnlySevenCells) {
    Grid3 g({2, 2, 2}, {}, {1, 1, 1});
    Mesh m({{2.5, 0, 0}, {0, 2.5, 0}, {0, 0, 2.5}}, {{0, 1, 2}});
    auto cells = m.voxels(g, {16, 8});
    EXPECT_EQ(cells.size(), 7u);
    for (auto pair : cells) {
        EXPECT_NE(pair.cell, (Cell{1, 1, 1}));
    }
}

} // namespace
