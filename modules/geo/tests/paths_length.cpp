#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Length, GapsRestartPrefixesWithoutJoiningRuns) {
    const std::array path{Point2{},      Point2{3, 4},  Point2{Limits::quiet_NaN(), 0},
                          Point2{10, 0}, Point2{10, 2}, Point2{10, 2}};
    const std::array<std::uint8_t, 6> mask{1, 1, 0, 1, 1, 1};
    std::array<std::optional<double>, 6> prefix{1, 1, 1, 1, 1, 1};
    EXPECT_EQ(length(path, mask, prefix), 7);
    EXPECT_EQ(prefix, (std::array<std::optional<double>, 6>{0, 5, std::nullopt, 0, 2, 2}));
    EXPECT_THROW((void)length(path), std::invalid_argument);
    EXPECT_THROW((void)length(path, mask, std::span(prefix).first(2)), std::invalid_argument);
}

TEST(Length, SpatialOpenPathAndEmptyCases) {
    EXPECT_EQ(length(std::span<const Point3>{}), 0);
    EXPECT_EQ(length(std::array{Point3{4, -1, 9}}), 0);
    EXPECT_DOUBLE_EQ(length(std::array{Point3{}, Point3{2, -3, 6}, Point3{2, -3, 8}}), 9);
    const std::array<std::uint8_t, 1> bad{2};
    EXPECT_THROW((void)length(std::array{Point2{}}, bad), std::invalid_argument);
}

TEST(Length, ShortEdgesSurviveAndOverflowIsExplicit) {
    const std::array path{Point2{},        Point2{1e16, 0}, Point2{1e16, 1},
                          Point2{1e16, 2}, Point2{1e16, 3}, Point2{1e16, 4}};
    EXPECT_EQ(length(path), 10000000000000004.);
    const std::array huge{Point2{-Limits::max(), 0}, Point2{Limits::max(), 0}};
    EXPECT_THROW((void)length(huge), std::range_error);
}

TEST(Length, LargeBatchPreservesSourceAndPrefixGuards) {
    constexpr std::size_t n = 100003;
    std::vector<Point3> input(n);
    for (std::size_t i = 0; i < n; ++i) {
        input[i] = {0, 0, double(i)};
    }
    const auto original = input;
    std::vector<std::optional<double>> output(n + 2, -1);
    EXPECT_EQ(length(input, {}, std::span(output).subspan(1, n)), n - 1);
    EXPECT_EQ(output.front(), -1);
    EXPECT_EQ(output.back(), -1);
    EXPECT_EQ(output[n], n - 1);
    EXPECT_EQ(input, original);
}

} // namespace
