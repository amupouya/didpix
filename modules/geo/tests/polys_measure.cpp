#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

namespace {

using namespace didpix::geo;

TEST(Measure, OffCenterHoleSubtractsAreaAndAddsPerimeter) {
    Polys input{{{{0, 0}, {10, 0}, {10, 8}, {0, 8}}, {{{2, 2}, {6, 2}, {6, 4}, {2, 4}}}}};
    for (int pass = 0; pass < 2; ++pass) {
        const auto m = measure(input);
        EXPECT_EQ(m.area, 72);
        EXPECT_EQ(area(input), 72);
        EXPECT_EQ(m.perimeter, 48);
        EXPECT_EQ(m.bounds, (XYXY{0, 0, 10, 8}));
        ASSERT_TRUE(m.centroid);
        EXPECT_DOUBLE_EQ(m.centroid->x, 368. / 72);
        EXPECT_DOUBLE_EQ(m.centroid->y, 296. / 72);
        std::reverse(input[0].shell.begin(), input[0].shell.end());
    }
}

TEST(Measure, DisconnectedCentroidIsAreaWeighted) {
    const Polys input{{{{-2, -1}, {0, -1}, {0, 1}, {-2, 1}}, {}},
                      {{{2, 1}, {6, 1}, {6, 3}, {2, 3}}, {}}};
    const auto m = measure(input);
    EXPECT_EQ(m.area, 12);
    EXPECT_EQ(m.bounds, (XYXY{-2, -1, 6, 3}));
    ASSERT_TRUE(m.centroid);
    EXPECT_DOUBLE_EQ(m.centroid->x, 28. / 12);
    EXPECT_DOUBLE_EQ(m.centroid->y, 16. / 12);
}

TEST(Measure, EmptyAndUnrepresentableRegions) {
    const auto m = measure(Polys{});
    EXPECT_EQ(m.area, 0);
    EXPECT_EQ(m.perimeter, 0);
    EXPECT_FALSE(m.centroid);
    EXPECT_FALSE(m.bounds);
    const Polys huge{{{{0, 0}, {1e200, 0}, {1e200, 1e200}, {0, 1e200}}, {}}};
    EXPECT_THROW((void)measure(huge), std::range_error);
    EXPECT_THROW((void)area(huge), std::range_error);
    EXPECT_THROW((void)measure(Polys(1)), std::invalid_argument);
}

TEST(Measure, LargeOffsetPreservesFractionalCentroid) {
    constexpr double s = 1e14;
    const Polys input{{{{s, s}, {s + 3, s}, {s + 3, s + 1}, {s, s + 1}}, {}}};
    EXPECT_EQ(measure(input).centroid, (Point2{s + 1.5, s + 0.5}));
}

} // namespace
