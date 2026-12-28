#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace didpix::geo;
using enum PointStatus;
using Limits = std::numeric_limits<double>;

TEST(Validate, OriginMissingAndInvalidKeepTheirSlots) {
    const std::array input{Point2{0, 0}, Point2{Limits::quiet_NaN(), 1},
                           Point2{3, Limits::infinity()}, Point2{-1, -2}};
    const std::array<std::uint8_t, 4> mask{1, 0, 1, 1};
    std::array<PointStatus, 4> out{};
    validate(input, out, mask);
    EXPECT_EQ(out, (std::array{valid, missing, nonfinite, valid}));
    validate(input, out);
    EXPECT_EQ(out[1], nonfinite);
}

TEST(Validate, InspectsZAndAcceptsEmptyBatches) {
    EXPECT_NO_THROW(validate(std::span<const Point3>{}, {}));
    std::array<PointStatus, 1> out{};
    validate(std::array{Point3{1, 2, -Limits::infinity()}}, out);
    EXPECT_EQ(out[0], nonfinite);
    validate(std::array{Point3{1, 2, Limits::max()}}, out);
    EXPECT_EQ(out[0], valid);
}

TEST(Validate, RejectsInvalidMaskAndOutputContracts) {
    const std::array input{Point2{}, Point2{}};
    std::array<PointStatus, 2> out{missing, missing};
    EXPECT_THROW(validate(input, std::span(out).first(1)), std::invalid_argument);
    EXPECT_THROW(validate(input, out, (std::array<std::uint8_t, 1>{1})), std::invalid_argument);
    EXPECT_THROW(
        validate(input, out, Presence{reinterpret_cast<const std::uint8_t *>(out.data()), 2}),
        std::invalid_argument);
    EXPECT_EQ(out, (std::array{missing, missing}));
    const std::array<std::uint8_t, 2> bad{1, 2};
    EXPECT_THROW(validate(input, out, bad), std::invalid_argument);
}

TEST(Validate, LargeBatchPreservesInputAndGuardRows) {
    constexpr std::size_t n = 100003;
    std::vector<Point3> input(n, Point3{-1, 0, 5});
    std::vector<std::uint8_t> mask(n, 1);
    mask[n / 2] = 0;
    std::vector<PointStatus> out(n + 2, nonfinite);
    validate(input, std::span(out).subspan(1, n), mask);
    EXPECT_EQ(out.front(), nonfinite);
    EXPECT_EQ(out.back(), nonfinite);
    for (std::size_t i = 0; i < n; ++i) {
        ASSERT_EQ(input[i], (Point3{-1, 0, 5}));
        ASSERT_EQ(mask[i], i != n / 2);
        ASSERT_EQ(out[i + 1], i == n / 2 ? missing : valid);
    }
}

} // namespace
