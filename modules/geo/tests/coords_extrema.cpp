#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
constexpr double nan_value = std::numeric_limits<double>::quiet_NaN();

TEST(Extrema, IndependentAxesRetainFirstOriginalIndices) {
    const std::array input{Point2{2, 4}, Point2{nan_value, 99}, Point2{-1, 4}, Point2{2, -3}};
    const std::array<std::uint8_t, 4> mask{1, 0, 1, 1};
    const auto result = extrema(input, mask);
    ASSERT_TRUE(result);
    EXPECT_EQ(result->x, (AxisExtrema{-1, 2, 2, 0}));
    EXPECT_EQ(result->y, (AxisExtrema{-3, 4, 3, 0}));
}

TEST(Extrema, SpatialRangeStartsAfterGapAndAllowsFlatAxis) {
    const std::array input{Point3{}, Point3{4, -2, 7}, Point3{4, 5, -11}, Point3{4, 1, 10}};
    const std::array<std::uint8_t, 4> mask{0, 1, 1, 1};
    const auto result = extrema(input, mask);
    ASSERT_TRUE(result);
    EXPECT_EQ(result->x, (AxisExtrema{4, 4, 1, 1}));
    EXPECT_EQ(result->y, (AxisExtrema{-2, 5, 1, 2}));
    EXPECT_EQ(result->z, (AxisExtrema{-11, 10, 2, 3}));
}

TEST(Extrema, EmptyAllMissingAndSingleton) {
    EXPECT_FALSE(extrema(std::span<const Point2>{}));
    const std::array<std::uint8_t, 1> none{0};
    EXPECT_FALSE(extrema(std::array{Point3{1, 2, nan_value}}, none));
    const auto one = extrema(std::array{Point2{-7, 1}});
    ASSERT_TRUE(one);
    EXPECT_EQ(one->x, (AxisExtrema{-7, -7, 0, 0}));
    EXPECT_EQ(one->y, (AxisExtrema{1, 1, 0, 0}));
}

TEST(Extrema, RejectsInvalidRowsAndMasks) {
    const std::array input{Point3{}, Point3{1, 2, nan_value}};
    const std::array<std::uint8_t, 2> bad{1, 255};
    EXPECT_THROW((void)extrema(input), std::invalid_argument);
    EXPECT_THROW((void)extrema(input, bad), std::invalid_argument);
    EXPECT_THROW((void)extrema(input, std::span(bad).first(1)), std::invalid_argument);
}

} // namespace
