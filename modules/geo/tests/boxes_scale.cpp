#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

template <class Box>
void check_scale(Box pixels, Box normalized) {
    std::array<Box, 1> result{};
    normalize(std::array{pixels}, {100, 80}, result);
    EXPECT_EQ(result[0], normalized);
    denormalize(std::array{normalized}, {100, 80}, result);
    auto [x, y, a, b] = result[0];
    auto [u, v, c, d] = pixels;
    EXPECT_NEAR(x, u, 1e-12);
    EXPECT_NEAR(y, v, 1e-12);
    EXPECT_NEAR(a, c, 1e-12);
    EXPECT_NEAR(b, d, 1e-12);
}

TEST(Scale, NonSquareAllRepresentations) {
    check_scale(XYXY{75, 32, 115, 48}, XYXY{0.75, 0.4, 1.15, 0.6});
    check_scale(XYWH{-25, 32, 40, 16}, XYWH{-0.25, 0.4, 0.4, 0.2});
    check_scale(CXCYWH{95, 40, 40, 16}, CXCYWH{0.95, 0.5, 0.4, 0.2});
}

TEST(Scale, RejectsInvalidDimensionsAndLossOfExtent) {
    using L = std::numeric_limits<double>;
    std::array<XYWH, 1> out{};
    const std::array input{XYWH{0, 0, 1, 1}};
    for (double bad : {0., -1., L::infinity(), L::quiet_NaN()}) {
        EXPECT_THROW(normalize(input, {bad, 1}, out), std::invalid_argument);
        EXPECT_THROW(denormalize(input, {1, bad}, out), std::invalid_argument);
    }
    EXPECT_THROW(normalize((std::array{XYWH{0, 0, L::denorm_min(), 1}}), {2, 1}, out),
                 std::range_error);
    EXPECT_THROW(denormalize((std::array{XYWH{0, 0, L::max(), 1}}), {2, 1}, out), std::range_error);
}

TEST(Scale, RejectsOverlapBeforeWritingAndAcceptsAdjacentBuffers) {
    std::array<XYXY, 4> data;
    data.fill({1, 2, 3, 4});
    auto before = data;
    auto first = std::span(data).first(2);
    auto middle = std::span(data).subspan(1, 2);
    EXPECT_THROW(normalize(first, {3, 4}, first), std::invalid_argument);
    EXPECT_THROW(normalize(first, {3, 4}, middle), std::invalid_argument);
    EXPECT_THROW(denormalize(middle, {3, 4}, first), std::invalid_argument);
    EXPECT_EQ(data, before);
    denormalize(first, {2, 3}, std::span(data).last(2));
    EXPECT_EQ(data.back(), (XYXY{2, 6, 6, 12}));
}

} // namespace
