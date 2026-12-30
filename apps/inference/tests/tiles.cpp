#include <didpix/apps/inference/tiles.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Tiles, EdgeAnchorCoversTheLastPixelWithoutExtraPadding) {
    media::Image image{{11, 7, img::Format::rgb, img::DType::u8},
                       {img::DType::u8, {7, 11, 3}, 231}};
    auto jobs = tiles({1, 3, 7}, image.view(), {5, 4, 1, 1});
    ASSERT_EQ(jobs.size(), 6u);
    EXPECT_EQ(jobs.back().crop, (predict::Window{6, 3, 5, 4}));
    EXPECT_EQ(jobs[1].crop->x, 4);
    EXPECT_EQ(jobs.back().tile, 6u);
    EXPECT_THROW((void)tiles({}, test::pixels(), {2, 2, 2}), std::invalid_argument);
    EXPECT_THROW((void)tiles({}, test::pixels(), {1, 1, 0, 0, 1}), std::length_error);
}

TEST(Tiles, PartialOverlapSuppressesDuplicateAndKeepsTouchingNeighbor) {
    auto b = test::saved();
    auto a = test::region(.9), partial = test::region(.8), neighbor = test::region(.7);
    a.tile = 1;
    partial.tile = neighbor.tile = 2;
    partial.bounds = {4, 1, 6, 6};
    neighbor.bounds = {6, 1, 9, 6};
    auto d = tune(*b.profile, std::array{a, partial, neighbor}, {.nms = {.seam_cover = .8}});
    EXPECT_EQ(d.selection.kept, (std::vector<size_t>{0, 2}));
    EXPECT_EQ(d.selection.suppressed.at(0).removed, 1u);
}

} // namespace didpix::apps::inference
