#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace didpix::geo;
// The first two rows come from the 100 x 80 detection example. Each layout
// is specified independently so inverse conversions cannot mask a shared bug.
constexpr std::array<XYXY, 4> corners{
    {{40, 20, 60, 60}, {75, 32, 115, 48}, {-3.5, 1.25, -1, 5.25}, {0, 0, 1, 1}}};
constexpr std::array<XYWH, 4> origins{
    {{40, 20, 20, 40}, {75, 32, 40, 16}, {-3.5, 1.25, 2.5, 4}, {0, 0, 1, 1}}};
constexpr std::array<CXCYWH, 4> centers{
    {{50, 40, 20, 40}, {95, 40, 40, 16}, {-2.25, 3.25, 2.5, 4}, {0.5, 0.5, 1, 1}}};

template <class From, class To, std::size_t N>
void expect_conversion(const std::array<From, N> &input, const std::array<To, N> &expected) {
    std::array<To, N> actual{};
    convert(input, actual);
    EXPECT_EQ(actual, expected);
}

TEST(Convert, AllSixDirectionsMatchKnownCoordinates) {
    expect_conversion(corners, origins);
    expect_conversion(corners, centers);
    expect_conversion(origins, corners);
    expect_conversion(origins, centers);
    expect_conversion(centers, corners);
    expect_conversion(centers, origins);
}

TEST(Convert, FractionalCoordinatesKeepTheirUnits) {
    std::array<XYXY, 1> out{};
    convert(std::array{CXCYWH{0.95, 0.5, 0.4, 0.2}}, out);
    EXPECT_NEAR(out[0].x1, 0.75, 1e-15);
    EXPECT_NEAR(out[0].y1, 0.4, 1e-15);
    EXPECT_NEAR(out[0].x2, 1.15, 1e-15);
    EXPECT_NEAR(out[0].y2, 0.6, 1e-15);
}

TEST(Convert, EmptyAndMismatchedBatches) {
    std::array<XYWH, 0> empty{};
    EXPECT_NO_THROW(convert(std::span<const XYXY>{}, empty));
    auto out = origins;
    EXPECT_THROW(convert(std::span(corners).first(3), out), std::invalid_argument);
    EXPECT_EQ(out, origins);
}

TEST(Convert, PreservesInputAndGuardRows) {
    std::vector<XYWH> in(100003, origins[2]);
    std::vector<XYXY> out(in.size() + 2, corners[0]);
    convert(in, std::span(out).subspan(1, in.size()));
    EXPECT_EQ(out.front(), corners[0]);
    EXPECT_EQ(out.back(), corners[0]);
    for (std::size_t i = 0; i < in.size(); ++i) {
        ASSERT_EQ(in[i], origins[2]);
        ASSERT_EQ(out[i + 1], corners[2]);
    }
}

TEST(Convert, RejectsInvalidRowsAndNonfiniteFields) {
    using L = std::numeric_limits<double>;
    auto in = corners;
    auto out = centers;
    for (auto bad : {XYXY{0, 0, 0, 1}, XYXY{0, 2, 1, 0}, XYXY{L::quiet_NaN(), 0, 1, 1},
                     XYXY{0, 0, 1, L::infinity()}}) {
        in[2] = bad;
        EXPECT_THROW(convert(in, out), std::invalid_argument);
    }
    std::array<XYXY, 1> edges{};
    EXPECT_THROW(convert((std::array{XYWH{0, 0, -1, 1}}), edges), std::invalid_argument);
    EXPECT_THROW(convert((std::array{CXCYWH{0, 0, 1, 0}}), edges), std::invalid_argument);
}

TEST(Convert, DistinguishesOverflowAndCollapsedEdges) {
    constexpr double top = std::numeric_limits<double>::max();
    std::array<CXCYWH, 1> center{};
    std::array<XYXY, 1> out{};
    convert(std::array{XYXY{top / 2, 0, top, 1}}, center);
    EXPECT_EQ(center[0], (CXCYWH{top * 0.75, 0.5, top / 2, 1}));
    EXPECT_THROW(convert((std::array{XYXY{-top, 0, top, 1}}), center), std::range_error);
    EXPECT_THROW(convert((std::array{XYWH{top, 0, 1, 1}}), out), std::range_error);
    EXPECT_THROW(convert((std::array{CXCYWH{top, 0, top, 1}}), out), std::range_error);
}

TEST(Convert, DirectCenterConversionPreservesSmallExtents) {
    std::array<CXCYWH, 1> out{};
    convert(std::array{XYWH{1e25, -1e25, 1, 2}}, out);
    EXPECT_EQ(out[0], (CXCYWH{1e25, -1e25, 1, 2}));
}

} // namespace
