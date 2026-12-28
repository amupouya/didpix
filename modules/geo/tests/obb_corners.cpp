#include <didpix/geo/obb.hpp>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <algorithm>

namespace {

using namespace didpix::geo;
using std::numbers::pi;

TEST(Corners, WidthFirstAndFourQuarterTurns) {
    OBB box{5, 3, 6, 2, 0};
    const Quad initial{{{2, 2}, {8, 2}, {8, 4}, {2, 4}}};
    EXPECT_EQ(corners(box), initial);
    Quad expected = initial;
    for (int k = 1; k <= 4; ++k) {
        box.angle = k * pi / 2;
        for (auto &p : expected) {
            p = {5 - (p.y - 3), 3 + (p.x - 5)};
        }
        EXPECT_EQ(corners(box), expected);
    }
    EXPECT_EQ(corners(box), initial);
}

TEST(Corners, RotatedUnequalSidesMatchThreeFourFiveTriangle) {
    const OBB b{2, 1, 10, 5, std::atan2(4., 3.)};
    const Quad known{{{1, -4.5}, {7, 3.5}, {3, 6.5}, {-3, -1.5}}};
    const auto q = corners(b);
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_NEAR(q[i].x, known[i].x, 2e-15);
        EXPECT_NEAR(q[i].y, known[i].y, 2e-15);
    }
}

TEST(Corners, AllCyclicOrdersAndBothWindingsRecoverTheSameBox) {
    Quad q{{{1, -4.5}, {7, 3.5}, {3, 6.5}, {-3, -1.5}}};
    for (int j = 0; j < 2; ++j) {
        for (int i = 0; i < 4; ++i) {
            const auto b = from_corners(q);
            ASSERT_TRUE(b);
            EXPECT_EQ(b->cx, 2);
            EXPECT_EQ(b->cy, 1);
            EXPECT_EQ(b->w, 10);
            EXPECT_EQ(b->h, 5);
            EXPECT_NEAR(b->angle, std::atan2(4., 3.), 1e-15);
            std::rotate(q.begin(), q.begin() + 1, q.end());
        }
        std::reverse(q.begin(), q.end());
    }
}

TEST(Corners, ExactRecognitionNeverRepairsOrFits) {
    EXPECT_FALSE(from_corners(Quad{{{0, 0}, {4, 0}, {5, 2}, {1, 2}}}));
    EXPECT_FALSE(from_corners(Quad{{{0, 0}, {4, 2}, {4, 0}, {0, 2}}}));
    EXPECT_FALSE(from_corners(Quad{{{0, 0}, {4, 0}, {4, 0}, {0, 2}}}));
    EXPECT_FALSE(from_corners(Quad{{{0, 0}, {4, 0}, {4, 2}, {0, std::nextafter(2., 3.)}}}));
    EXPECT_FALSE(from_corners(
        Quad{{{0, 0}, {1, 0}, {1, 1}, {std::numeric_limits<double>::denorm_min(), 1}}}));
    EXPECT_THROW((void)from_corners(Quad{{{0, 0}, {1, 1}, {1, 2}, {0, NAN}}}),
                 std::invalid_argument);
    const auto square = from_corners(Quad{{{0, -1}, {1, 0}, {0, 1}, {-1, 0}}});
    ASSERT_TRUE(square);
    EXPECT_EQ(square->angle, -pi / 4);
}

TEST(Corners, CheckRangeAndBatchContracts) {
    EXPECT_THROW((void)corners({1e20, 0, 1, 2, 0}), std::range_error);
    EXPECT_THROW((void)corners({0, 0, 0, 1, 0}), std::invalid_argument);
    const double max = std::numeric_limits<double>::max();
    EXPECT_THROW((void)corners({max, 2, max, 3, 0}), std::range_error);
    const std::array boxes{OBB{0, 0, 2, 2, 0}, OBB{4, 5, 4, 2, -pi / 2}};
    std::array<Quad, 2> out{};
    corners(boxes, out);
    EXPECT_EQ(out[0][0], (Point2{-1, -1}));
    EXPECT_EQ(out[1][0], (Point2{3, 7}));
    EXPECT_THROW(corners(boxes, std::span(out).first(1)), std::invalid_argument);
}

TEST(Corners, LargeAnglesKeepTheRepresentedDirection) {
    for (double a : {1e14, 1e20, -1e20, 1e300}) {
        const OBB box{0, 0, 4, 2, a};
        const auto q = corners(box);
        EXPECT_NEAR((q[1].x - q[0].x) / 4, std::cos(a), 1e-14);
        EXPECT_NEAR((q[1].y - q[0].y) / 4, std::sin(a), 1e-14);
        const auto c = canonical(box);
        EXPECT_NEAR(std::abs(std::cos(c.angle) * std::cos(a) + std::sin(c.angle) * std::sin(a)), 1,
                    1e-14);
    }
}

} // namespace
