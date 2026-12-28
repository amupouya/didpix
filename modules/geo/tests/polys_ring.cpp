#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Ring, OpenAndExplicitClosureHaveTheSameArea) {
    didpix::geo::Ring r{{-2, -1}, {3, -1}, {3, 2}, {-2, 2}};
    EXPECT_EQ(winding(r), Winding::counterclockwise);
    EXPECT_EQ(signed_area(r), 15);
    r.push_back(r.front());
    EXPECT_EQ(signed_area(r), 15);
    std::reverse(r.begin(), r.end());
    EXPECT_EQ(winding(r), Winding::clockwise);
    EXPECT_EQ(signed_area(r), -15);
    r.push_back(r.front());
    EXPECT_THROW((void)signed_area(r), std::invalid_argument);
}

TEST(Ring, ConcavityAndLargeCoordinateOffsets) {
    const double s = 1e14;
    const didpix::geo::Ring r{{s, s},         {s + 4, s},     {s + 4, s + 1},
                              {s + 1, s + 1}, {s + 1, s + 3}, {s, s + 3}};
    EXPECT_EQ(signed_area(r), 6);
    EXPECT_EQ(winding(r), Winding::counterclockwise);
}

TEST(Ring, DegenerateAndNonfiniteInput) {
    const didpix::geo::Ring line{{0, 0}, {1, 1}, {2, 2}};
    EXPECT_THROW((void)winding(line), std::invalid_argument);
    EXPECT_THROW((void)signed_area({}), std::invalid_argument);
    const didpix::geo::Ring bad{{0, 0}, {1, 0}, {0, std::numeric_limits<double>::infinity()}};
    EXPECT_THROW((void)winding(bad), std::invalid_argument);
}

} // namespace
