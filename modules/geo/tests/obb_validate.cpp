#include <didpix/geo/obb.hpp>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using std::numbers::pi;

TEST(Validate, PerRowDiagnosticsPreserveOrder) {
    const auto nan = std::numeric_limits<double>::quiet_NaN();
    const auto inf = std::numeric_limits<double>::infinity();
    const std::array boxes{OBB{-4, 0, 1, 2, -7}, OBB{0, 0, 0, 1, 0},  OBB{nan, 0, -1, 2, 0},
                           OBB{1, 1, 4, 5, inf}, OBB{0, 1, 3, -2, 0}, OBB{1, 1, 1, 1, 0}};
    std::array<BoxIssue, 6> out{};
    validate(boxes, out);
    using enum BoxIssue;
    EXPECT_EQ(out, (std::array{none, invalid_extent, nonfinite, nonfinite, invalid_extent, none}));
    EXPECT_THROW(validate(boxes, std::span(out).first(4)), std::invalid_argument);
    EXPECT_THROW((void)canonical(boxes[3]), std::invalid_argument);
    EXPECT_THROW((void)canonical(boxes[1]), std::invalid_argument);
}

TEST(Validate, AngleWrapAndSideSwap) {
    const OBB want{3, -7, 8, 2, -pi / 2};
    for (double a : {pi / 2, -pi / 2, 3 * pi / 2, -3 * pi / 2}) {
        EXPECT_EQ(canonical({3, -7, 8, 2, a}), want);
    }
    EXPECT_EQ(canonical({3, -7, 2, 8, 0}), want);
    EXPECT_EQ(canonical({3, -7, 2, 8, pi / 2}), (OBB{3, -7, 8, 2, 0}));
    EXPECT_FALSE(std::signbit(canonical({0, 0, 8, 2, -pi}).angle));
    EXPECT_EQ(canonical({0, 0, 3, 2, pi / 2 - 1e-10}).angle, pi / 2 - 1e-10);
}

TEST(Validate, SquaresAndNearlyEqualSidesHaveDifferentPeriods) {
    EXPECT_EQ(canonical({0, 0, 2, 2, pi / 4}).angle, -pi / 4);
    EXPECT_EQ(canonical({0, 0, 2, 2, pi / 2}).angle, 0);
    EXPECT_EQ(canonical({0, 0, std::nextafter(2., 3.), 2, pi / 4}).angle, pi / 4);
    for (double a : {0.003, -1.7, 0., 1e12, -1e12, std::numeric_limits<double>::max()}) {
        const auto b = canonical({1, 3, 2, 4, a});
        EXPECT_GE(b.angle, -pi / 2);
        EXPECT_LT(b.angle, pi / 2);
        EXPECT_EQ(canonical(b), b);
    }
}

TEST(Validate, BatchesProtectSourcesAndGuardSlots) {
    std::array boxes{OBB{3, 1, 2, 4, 0}, OBB{0, 0, 1, 1, -pi / 2}};
    const auto before = boxes;
    std::array<OBB, 4> out{};
    canonical(boxes, std::span(out).subspan(1, 2));
    EXPECT_EQ(out[0], OBB{});
    EXPECT_EQ(out[1], (OBB{3, 1, 4, 2, -pi / 2}));
    EXPECT_EQ(out[2], (OBB{0, 0, 1, 1, 0}));
    EXPECT_EQ(out[3], OBB{});
    EXPECT_EQ(boxes, before);
    EXPECT_THROW(canonical(boxes, boxes), std::invalid_argument);
    EXPECT_THROW(canonical(boxes, out), std::invalid_argument);
    EXPECT_NO_THROW(canonical({}, {}));
}

} // namespace
