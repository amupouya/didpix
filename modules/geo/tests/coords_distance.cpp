#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Distance, KnownOffsetsInTwoAndThreeDimensions) {
    EXPECT_DOUBLE_EQ(distance(Point2{-2, 1}, Point2{1, -3}), 5);
    EXPECT_DOUBLE_EQ(distance(Point3{-1, 2, 4}, Point3{1, -1, 10}), 7);
    EXPECT_DOUBLE_EQ(distance(Point2{}, Point2{0.3, 0.4}), 0.5);
}

TEST(Distance, AlignedMasksDistinguishMissingFromZero) {
    const std::array a{Point2{}, Point2{Limits::quiet_NaN(), 0}, Point2{2, 3}, Point2{1, 1}};
    const std::array b{Point2{}, Point2{1, 0}, Point2{1, Limits::infinity()}, Point2{4, 5}};
    const std::array<std::uint8_t, 4> left{1, 0, 1, 1}, right{1, 1, 0, 1};
    std::array<std::optional<double>, 4> out{1, 1, 1, 1};
    distance(a, b, out, left, right);
    EXPECT_EQ(out[0], 0);
    EXPECT_FALSE(out[1]);
    EXPECT_FALSE(out[2]);
    EXPECT_EQ(out[3], 5);
    distance(Point2{1, 1}, a, out, left);
    EXPECT_FALSE(out[1]);
    EXPECT_EQ(out[3], 0);
}

TEST(Distance, SpatialAlignedAndReferenceRows) {
    const std::array a{Point3{2, -3, 6}, Point3{1, 1, 1}};
    const std::array b{Point3{}, Point3{1, 1, 3}};
    std::array<std::optional<double>, 2> out{};
    distance(a, b, out);
    ASSERT_TRUE(out[0]);
    EXPECT_DOUBLE_EQ(*out[0], 7);
    EXPECT_EQ(out[1], 2);
    distance(Point3{1, 1, -1}, b, out);
    EXPECT_EQ(out[1], 4);
    EXPECT_NO_THROW(distance(Point3{}, std::span<const Point3>{}, {}));
}

TEST(Distance, ExtremeFiniteNormsAndTrueOverflow) {
    EXPECT_DOUBLE_EQ(distance(Point2{}, Point2{3e200, 4e200}), 5e200);
    EXPECT_DOUBLE_EQ(distance(Point3{}, Point3{2e-200, -3e-200, 6e-200}), 7e-200);
    const double top = Limits::max();
    EXPECT_THROW((void)distance(Point3{top, 0, 0}, Point3{-top, 0, 0}), std::range_error);
    EXPECT_THROW((void)distance(Point2{}, Point2{top, top}), std::range_error);
}

TEST(Distance, ValidatesBothSidesEvenAcrossGaps) {
    const std::array a{Point2{}};
    const std::array bad{Point2{0, Limits::infinity()}};
    const std::array<std::uint8_t, 1> missing{0}, invalid{2};
    std::array<std::optional<double>, 1> out{42};
    EXPECT_THROW(distance(a, std::span<const Point2>{}, out), std::invalid_argument);
    EXPECT_EQ(out[0], 42);
    EXPECT_THROW(distance(a, bad, out, missing), std::invalid_argument);
    EXPECT_THROW(distance(a, a, out, missing, invalid), std::invalid_argument);
    EXPECT_THROW(distance(bad[0], a, out), std::invalid_argument);
    EXPECT_THROW((void)distance(a[0], bad[0]), std::invalid_argument);
}

TEST(Distance, MaskedSpatialRowsNeverEnterArithmetic) {
    const std::array input{Point3{Limits::max(), 0, 0}, Point3{1, 2, Limits::quiet_NaN()}};
    const std::array<std::uint8_t, 2> absent{0, 0};
    std::array<std::optional<double>, 2> out{1, 2};
    distance(Point3{-Limits::max(), 0, 0}, input, out, absent);
    EXPECT_FALSE(out[0]);
    EXPECT_FALSE(out[1]);
    const std::array<std::uint8_t, 2> first{1, 0};
    EXPECT_THROW(distance(Point3{-Limits::max(), 0, 0}, input, out, first), std::range_error);
}

} // namespace
