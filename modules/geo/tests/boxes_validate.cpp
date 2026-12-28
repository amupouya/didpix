#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Validate, KeepsMalformedAndOutsideRowsDistinct) {
    const std::array<XYXY, 4> in{{{0, 0, 100, 80},
                                  {1, 0, 0, 2},
                                  {0, 0, 1, std::numeric_limits<double>::quiet_NaN()},
                                  {75, 32, 115, 48}}};
    std::array<BoxCheck, 4> out{};
    validate(in, out, XYXY{0, 0, 100, 80});
    EXPECT_EQ(out[0].issue, BoxIssue::none);
    EXPECT_EQ(out[0].in_bounds, true);
    EXPECT_EQ(out[1].issue, BoxIssue::invalid_extent);
    EXPECT_FALSE(out[1].in_bounds.has_value());
    EXPECT_EQ(out[2].issue, BoxIssue::nonfinite);
    EXPECT_FALSE(out[2].in_bounds.has_value());
    EXPECT_EQ(out[3].issue, BoxIssue::none);
    EXPECT_EQ(out[3].in_bounds, false);
    validate(in, out);
    for (auto check : out) {
        EXPECT_FALSE(check.in_bounds.has_value());
    }
}

TEST(Validate, BoundsRespectEachRepresentationAndWindowOrigin) {
    std::array<BoxCheck, 2> out{};
    const XYXY bounds{-2, -1, 2, 1};
    validate(std::array{XYWH{-2, -1, 4, 2}, XYWH{-1, -1, 0, 1}}, out, bounds);
    EXPECT_EQ(out[0].in_bounds, true);
    EXPECT_EQ(out[1].issue, BoxIssue::invalid_extent);
    validate(std::array{CXCYWH{0, 0, 4, 2}, CXCYWH{0, 0, 5, 2}}, out, bounds);
    EXPECT_EQ(out[0].in_bounds, true);
    EXPECT_EQ(out[1].in_bounds, false);
    EXPECT_THROW(validate((std::array{bounds, bounds}), out, XYXY{}), std::invalid_argument);
    EXPECT_THROW(validate(std::array{bounds}, out), std::invalid_argument);
}

TEST(Validate, TinyPositiveExtentsAtAnExclusiveBoundaryAreOutside) {
    const XYXY bounds{0, 0, 100, 80};
    std::array<BoxCheck, 1> out{};
    validate(std::array{XYWH{100, 0, 1e-20, 1}}, out, bounds);
    EXPECT_EQ(out[0].in_bounds, false);
    validate(std::array{CXCYWH{1, 80, 1, 1e-20}}, out, bounds);
    EXPECT_EQ(out[0].in_bounds, false);
}

} // namespace
