#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>

namespace {

using namespace didpix::geo;

TEST(Windows, RetainsSourceSlotsAcrossDisjointCrops) {
    const std::array input{XYXY{-2, 0, 2, 4}, XYXY{4, 0, 6, 2}, XYXY{1, 1, 7, 3}};
    std::array<ClippedBox, 3> out;
    clip(input, {0, 0, 4, 4}, out);
    EXPECT_EQ(out[0].visibility, 0.5);
    EXPECT_FALSE(out[1].box);
    EXPECT_EQ(out[2].visibility, 0.5);
    clip(input, {4, 0, 8, 4}, out);
    EXPECT_FALSE(out[0].box);
    EXPECT_EQ(out[1].box, input[1]);
    EXPECT_EQ(out[2].box, (XYXY{4, 1, 7, 3}));
    EXPECT_EQ(clip(input[2], {4, 0, 8, 4}).visibility, 0.5);
    EXPECT_EQ(convert<CXCYWH>(input[0]), (CXCYWH{0, 2, 4, 4}));
    EXPECT_EQ(measure(input[1]).area, 4);
    EXPECT_EQ(normalize(input[1], {8, 4}), (XYXY{.5, 0, .75, .5}));
    EXPECT_EQ(denormalize(XYWH{.25, 0, .5, 1}, {8, 4}), (XYWH{2, 0, 4, 4}));
    EXPECT_EQ(validate(input[0], XYXY{0, 0, 4, 4}).in_bounds, false);
}

TEST(Windows, SeparatesBoundaryFromHalfOpenMembership) {
    XYXY b{0, 0, 5, 4};
    EXPECT_TRUE(contains(b, 0, 1));
    EXPECT_FALSE(contains(b, 5, 1));
    EXPECT_EQ(locate(b, 0, 1), BoxLocation::boundary);
    EXPECT_EQ(locate(b, 5, 1), BoxLocation::boundary);
    EXPECT_EQ(locate(b, 1, 1), BoxLocation::inside);
    EXPECT_EQ(locate(b, 6, 1), BoxLocation::outside);
}

} // namespace
