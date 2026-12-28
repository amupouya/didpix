#include <didpix/geo/obb.hpp>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <algorithm>
#include <random>

namespace {

using namespace didpix::geo;
using std::numbers::pi;

TEST(Fit, RotatedHullIgnoresRepeatedAndInteriorPoints) {
    const auto points = [] {
        return Ring{{1, -4.5}, {2, 1}, {-3, -1.5}, {7, 3.5}, {1, -4.5}, {3, 6.5}};
    };
    const auto cloud = points();
    const auto b = fit_obb(cloud);
    ASSERT_TRUE(b);
    EXPECT_NEAR(b->cx, 2, 1e-14);
    EXPECT_NEAR(b->cy, 1, 1e-14);
    EXPECT_NEAR(b->w, 10, 1e-14);
    EXPECT_NEAR(b->h, 5, 1e-14);
    EXPECT_NEAR(b->angle, std::atan2(4., 3.), 1e-14);
    EXPECT_EQ(cloud, points());
}

TEST(Fit, ExplicitlyLossyForConcavityHolesAndSeparatedParts) {
    const Polys input{{{{0, 0}, {4, 0}, {4, 4}, {0, 4}}, {{{1, 1}, {3, 1}, {3, 3}, {1, 3}}}},
                      {{{8, 0}, {10, 0}, {10, 4}, {8, 4}}, {}}};
    const auto b = fit_obb(input);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, (OBB{5, 2, 10, 4, 0}));
    EXPECT_EQ(area(input), 20);
    const Quad trapezoid{{{0, 0}, {6, 0}, {5, 2}, {1, 2}}};
    EXPECT_FALSE(from_corners(trapezoid));
    EXPECT_EQ(fit_obb(trapezoid), (OBB{3, 1, 6, 2, 0}));
}

TEST(Fit, DegeneracyAndBadInputsHaveDistinctResults) {
    EXPECT_FALSE(fit_obb(Polys{}));
    EXPECT_FALSE(fit_obb(Ring{}));
    EXPECT_FALSE(fit_obb(Ring{{2, 3}}));
    EXPECT_FALSE(fit_obb(Ring{{2, 3}, {2, 3}, {2, 3}}));
    EXPECT_FALSE(fit_obb(Ring{{0, 0}, {1, 1}, {3, 3}, {-1, -1}}));
    EXPECT_THROW((void)fit_obb(Ring{{NAN, 0}}), std::invalid_argument);
    EXPECT_THROW((void)fit_obb(Polys{{{{0, 0}, {4, 4}, {0, 4}, {4, 0}}, {}}}),
                 std::invalid_argument);
}

TEST(Fit, LargeTranslationAndExponentRange) {
    for (double scale : {1e-150, 1e150, 1.}) {
        const Ring points{{0, 0}, {6 * scale, 0}, {6 * scale, 2 * scale}, {0, 2 * scale}};
        const auto b = fit_obb(points);
        ASSERT_TRUE(b);
        EXPECT_NEAR(b->w / scale, 6, 1e-14);
        EXPECT_NEAR(b->h / scale, 2, 1e-14);
    }
    constexpr double v = 1e14;
    const Ring far{{v, v - 2}, {v + 2, v}, {v, v + 2}, {v - 2, v}};
    const auto b = fit_obb(far);
    ASSERT_TRUE(b);
    EXPECT_EQ(b->cx, v);
    EXPECT_EQ(b->cy, v);
    EXPECT_NEAR(b->w * b->h, 8, 1e-13);
}

// A minimum rectangle has a side parallel to a hull edge. Enumerate every
// point pair instead of computing a hull or using the production backend.
double reference(std::span<const Point2> points) {
    double best = std::numeric_limits<double>::infinity();
    for (auto a : points) {
        for (auto b : points) {
            if (a == b) {
                continue;
            }
            const double x = b.x - a.x, y = b.y - a.y;
            double lo = 0, hi = 0, bottom = 0, top = 0;
            for (auto p : points) {
                double u = (p.x - a.x) * x + (p.y - a.y) * y, v = (p.y - a.y) * x - (p.x - a.x) * y;
                lo = std::min(lo, u);
                hi = std::max(hi, u);
                bottom = std::min(bottom, v);
                top = std::max(top, v);
            }
            best = std::min(best, (hi - lo) * (top - bottom) / (x * x + y * y));
        }
    }
    return best;
}

TEST(Fit, IndependentExhaustiveReferenceAndEnclosure) {
    std::mt19937 gen(37);
    for (int sample = 0; sample < 64; ++sample) {
        std::array<Point2, 11> points;
        for (auto &p : points) {
            p = {double(gen() % 61) - 30, double(gen() % 61) - 30};
        }
        const auto b = fit_obb(points);
        ASSERT_TRUE(b);
        EXPECT_NEAR(b->w * b->h, reference(points), 1e-9);
        for (auto p : points) {
            const double x = p.x - b->cx, y = p.y - b->cy, c = std::cos(b->angle),
                         s = std::sin(b->angle);
            EXPECT_LE(std::abs(c * x + s * y), b->w / 2 + 1e-11);
            EXPECT_LE(std::abs(c * y - s * x), b->h / 2 + 1e-11);
        }
    }
}

} // namespace
