#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Clip, RetainsAllPositionsAndSourceCoordinates) {
    const std::array<XYXY, 4> input{
        {{75, 32, 115, 48}, {100, 30, 120, 40}, {-8, 20, -1, 22}, {3, 5, 7, 9}}};
    std::array<ClippedBox, 4> out{};
    clip(input, {0, 0, 100, 80}, out);
    EXPECT_EQ(out[0].box, (XYXY{75, 32, 100, 48}));
    EXPECT_EQ(out[0].visibility, 0.625);
    for (auto i : {1, 2}) {
        EXPECT_FALSE(out[i].box);
        EXPECT_EQ(out[i].visibility, 0);
    }
    EXPECT_EQ(out[3].box, input[3]);
    EXPECT_EQ(out[3].visibility, 1);
}

TEST(Clip, OffsetWindowAndExtremeExtents) {
    constexpr double top = std::numeric_limits<double>::max();
    std::array<ClippedBox, 1> out{};
    clip(std::array{XYXY{-4, -4, 4, 4}}, {-2, 0, 2, 2}, out);
    EXPECT_EQ(out[0].box, (XYXY{-2, 0, 2, 2}));
    EXPECT_EQ(out[0].visibility, 0.125);
    clip(std::array{XYXY{-top, -top, top, top}}, {0, 0, top, top}, out);
    EXPECT_EQ(out[0].visibility, 0.25);
}

TEST(Clip, RejectsInvalidWindowOrRow) {
    constexpr XYXY box{0, 0, 10, 10};
    std::array<ClippedBox, 1> out{};
    EXPECT_THROW(clip(std::array{box}, {}, out), std::invalid_argument);
    EXPECT_THROW(clip(std::array{XYXY{}}, box, out), std::invalid_argument);
}

} // namespace
