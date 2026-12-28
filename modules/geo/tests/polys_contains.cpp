#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

const Polys frame{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {{{2, 2}, {6, 2}, {6, 4}, {2, 4}}}}};

TEST(Contains, OuterAndInnerBoundariesHaveExplicitSemantics) {
    EXPECT_TRUE(contains(frame, {1, 1}));
    EXPECT_FALSE(contains(frame, {3, 3}));
    for (auto p : {Point2{0, 0}, Point2{10, 7}, Point2{2, 2}, Point2{4, 4}}) {
        EXPECT_TRUE(covers(frame, p));
        EXPECT_FALSE(contains(frame, p));
    }
    EXPECT_EQ(locate(Polys{}, {0, 0}), Location::outside);
}

TEST(Contains, BatchKeepsGuardsAndRejectsBadQueries) {
    using enum Location;
    const std::array q{Point2{-1, 0}, Point2{1, 1}, Point2{3, 3}, Point2{2, 3}, Point2{6, 4}};
    std::array<Location, 7> out{};
    out.fill(inside);
    locate(frame, q, std::span(out).subspan(1, 5));
    EXPECT_EQ(out, (std::array{inside, outside, inside, outside, boundary, boundary, inside}));
    EXPECT_THROW(locate(frame, q, out), std::invalid_argument);
    EXPECT_THROW((void)locate(frame, {0, std::numeric_limits<double>::quiet_NaN()}),
                 std::invalid_argument);
    EXPECT_NO_THROW(locate(frame, {}, {}));
}

TEST(Contains, PolygonCoverageChecksEdgesAndHoles) {
    const Polys across{{{{1, 1}, {8, 1}, {8, 5}, {1, 5}}, {}}};
    for (auto p : across[0].shell) {
        EXPECT_TRUE(contains(frame, p));
    }
    EXPECT_FALSE(covers(frame, across));
    EXPECT_TRUE(covers(frame, frame));
    EXPECT_FALSE(covers(frame, Polys{}));
    EXPECT_THROW((void)covers(frame, Polys(1)), std::invalid_argument);
}

TEST(Contains, IslandInsideAHoleIsFilled) {
    auto region = frame;
    region.push_back({{{3, 2.5}, {5, 2.5}, {5, 3.5}, {3, 3.5}}, {}});
    EXPECT_EQ(locate(region, {4, 3}), Location::inside);
    EXPECT_EQ(locate(region, {2.5, 3}), Location::outside);
}

} // namespace
