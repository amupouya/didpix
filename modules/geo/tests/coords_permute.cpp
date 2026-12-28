#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Permute, ThreeCycleCarriesMissingCoordinatesAndMask) {
    const std::array input{Point2{-1, 2}, Point2{std::numeric_limits<double>::quiet_NaN(), 72},
                           Point2{13, 3}};
    const std::array<std::uint8_t, 3> mask{1, 0, 1};
    const std::array<std::size_t, 3> order{2, 0, 1};
    std::array<Point2, 3> out{};
    std::array<std::uint8_t, 3> flags{};
    permute(input, order, out, flags, mask);
    EXPECT_EQ(out[0], (Point2{13, 3}));
    EXPECT_EQ(out[1], (Point2{-1, 2}));
    EXPECT_TRUE(std::isnan(out[2].x));
    EXPECT_EQ(out[2].y, 72);
    EXPECT_EQ(flags, (std::array<std::uint8_t, 3>{1, 1, 0}));
    EXPECT_THROW(permute(input, order, out, flags), std::invalid_argument);
}

TEST(Permute, SwappingLandmarksDoesNotReflectGeometry) {
    const std::array input{Point3{-2, 1, 7}, Point3{4, 5, 8}, Point3{0, 6, 9}};
    const std::array<std::size_t, 3> order{1, 0, 2};
    std::array<Point3, 3> out{};
    std::array<std::uint8_t, 3> flags{};
    permute(input, order, out, flags);
    EXPECT_EQ(out, (std::array{Point3{4, 5, 8}, Point3{-2, 1, 7}, Point3{0, 6, 9}}));
    EXPECT_EQ(flags, (std::array<std::uint8_t, 3>{1, 1, 1}));
}

TEST(Permute, RejectsDuplicatesAndOutOfRangeIndices) {
    const std::array<Point2, 3> input{};
    std::array<Point2, 3> out{};
    std::array<std::uint8_t, 3> flags{};
    const std::array<std::size_t, 3> repeated{0, 2, 0}, beyond{0, 3, 1},
        huge{0, 1, std::numeric_limits<std::size_t>::max()};
    EXPECT_THROW(permute(input, repeated, out, flags), std::invalid_argument);
    EXPECT_THROW(permute(input, beyond, out, flags), std::out_of_range);
    EXPECT_THROW(permute(input, huge, out, flags), std::out_of_range);
}

TEST(Permute, RequiresMatchingLengthsBeforeWriting) {
    EXPECT_NO_THROW(permute(std::span<const Point3>{}, {}, {}, {}));
    const std::array<Point3, 2> input{};
    const std::array<std::size_t, 2> order{1, 0};
    std::array<Point3, 2> out{};
    std::array<std::uint8_t, 2> flags{42, 43};
    const auto one = std::span(flags).first(1);
    EXPECT_THROW(permute(input, order, out, one), std::invalid_argument);
    EXPECT_THROW(permute(input, std::span(order).first(1), out, one), std::invalid_argument);
    EXPECT_THROW(permute(input, order, std::span(out).first(1), flags), std::invalid_argument);
    EXPECT_EQ(flags, (std::array<std::uint8_t, 2>{42, 43}));
    const std::array<std::uint8_t, 2> invalid{0, 2};
    EXPECT_THROW(permute(input, order, out, flags, invalid), std::invalid_argument);
}

TEST(Permute, RejectsAliasingBeforeUsingMaskAsScratch) {
    std::array rows{Point2{1, 2}, Point2{3, 4}, Point2{5, 6}};
    const auto before = rows;
    const auto input = std::span(rows).first(2);
    const std::array<std::size_t, 2> order{1, 0};
    std::array<Point2, 2> out{};
    std::array<std::uint8_t, 2> flags{1, 0};
    EXPECT_THROW(permute(input, order, std::span(rows).last(2), flags), std::invalid_argument);
    EXPECT_THROW(permute(input, order, out, flags, flags), std::invalid_argument);
    const std::span alias{reinterpret_cast<std::uint8_t *>(out.data()), 2u};
    EXPECT_THROW(permute(input, order, out, alias), std::invalid_argument);
    EXPECT_EQ(rows, before);
    EXPECT_EQ(flags, (std::array<std::uint8_t, 2>{1, 0}));
}

} // namespace
