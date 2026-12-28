#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Measure, ExactFractionalSizesAndNegativeOrigin) {
    std::array<BoxMetrics, 2> m{};
    measure(std::array{XYXY{-3.5, 1.25, -1, 5.25}, XYXY{75, 32, 115, 48}}, m);
    EXPECT_EQ(m[0].width, 2.5);
    EXPECT_EQ(m[0].height, 4);
    EXPECT_EQ(m[0].area, 10);
    EXPECT_EQ(m[0].aspect_ratio, 0.625);
    EXPECT_EQ(m[0].cx, -2.25);
    EXPECT_EQ(m[0].cy, 3.25);
    EXPECT_EQ(m[1].area, 640);
    EXPECT_EQ(m[1].aspect_ratio, 2.5);
}

TEST(Measure, DoesNotRequireRepresentableCorners) {
    std::array<BoxMetrics, 1> m{};
    measure(std::array{XYWH{1e25, -1, 2, 4}}, m);
    EXPECT_EQ(m[0].area, 8);
    EXPECT_EQ(m[0].cy, 1);
    measure(std::array{CXCYWH{95, 40, 40, 16}}, m);
    EXPECT_EQ(m[0].area, 640);
    EXPECT_EQ(m[0].cx, 95);
    EXPECT_EQ(m[0].cy, 40);
}

TEST(Measure, RejectsInvalidAndOutOfRangeMeasurements) {
    std::array<BoxMetrics, 1> m{};
    constexpr double top = std::numeric_limits<double>::max();
    EXPECT_THROW(measure(std::array{XYXY{}}, m), std::invalid_argument);
    EXPECT_THROW(measure((std::array{XYWH{0, 0, top, 2}}), m), std::range_error);
    EXPECT_THROW(measure((std::array{XYWH{0, 0, top, 0.5}}), m), std::range_error);
    EXPECT_THROW(measure((std::array{CXCYWH{0, 0, 1e-300, 1e-300}}), m), std::range_error);
}

} // namespace
