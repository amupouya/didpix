#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <bit>
#include <cmath>
#include <stdexcept>

namespace {

using namespace didpix::geo;

Polys rect(double x, double y, double x2, double y2) {
    return {{{{x, y}, {x2, y}, {x2, y2}, {x, y2}}, {}}};
}

TEST(Boolean, DifferenceCreatesHolesAndSeparatedParts) {
    const auto base = rect(0, 0, 10, 8);
    const auto hole = rect(2, 2, 6, 4);
    const Polys expected{{base[0].shell, {{{2, 2}, {2, 4}, {6, 4}, {6, 2}}}}};
    EXPECT_EQ(difference(base, hole), expected);
    EXPECT_EQ(symmetric_difference(hole, base), expected);
    const auto parts = difference(base, rect(4, -1, 6, 10));
    ASSERT_EQ(parts.size(), 2u);
    EXPECT_EQ(parts[0], rect(0, 0, 4, 8).front());
    EXPECT_EQ(parts[1], rect(6, 0, 10, 8).front());
    EXPECT_EQ(base, rect(0, 0, 10, 8));
}

TEST(Boolean, TouchingEdgesAndPointsHaveNoSharedArea) {
    const auto a = rect(0, 0, 2, 2), b = rect(2, 0, 4, 2), c = rect(2, 2, 3, 3);
    EXPECT_TRUE(intersection(a, b).empty());
    EXPECT_TRUE(intersection(a, c).empty());
    EXPECT_EQ(unite(a, b).size(), 1u);
    EXPECT_EQ(unite(a, c).size(), 2u);
    auto mixed = a;
    mixed.push_back(rect(3, 0, 6, 2).front());
    EXPECT_EQ(intersection(mixed, b), rect(3, 0, 4, 2));
}

TEST(Boolean, FractionalIntersectionPreservesSubpixelVertices) {
    const Polys tri{{{{0, 0}, {3, 0}, {0, 2}}, {}}};
    const auto frame = rect(0.75, -1, 4, 4);
    const Polys want{{{{0.75, 0}, {3, 0}, {0.75, 1.5}}, {}}};
    EXPECT_EQ(intersection(tri, frame), want);
    EXPECT_EQ(intersection(frame, tri), want);
    EXPECT_EQ(area(want), 1.6875);
}

TEST(Boolean, EmptyOperandsAndMalformedShapes) {
    const auto a = rect(0, 0, 3, 3);
    EXPECT_EQ(unite(Polys{}, a), a);
    EXPECT_EQ(difference(a, Polys{}), a);
    EXPECT_TRUE(intersection(a, Polys{}).empty());
    EXPECT_TRUE(symmetric_difference(a, a).empty());
    EXPECT_THROW((void)intersection(Polys{}, Polys(1)), std::invalid_argument);
    EXPECT_THROW((void)unite(Polys(1), a), std::invalid_argument);
}

TEST(Boolean, ClipSplitsConcaveRegionAndOpensHole) {
    const Polys u{{{{0, 0}, {6, 0}, {6, 6}, {4, 6}, {4, 2}, {2, 2}, {2, 6}, {0, 6}}, {}}};
    const auto cropped = clip(u, {-1, 3, 7, 5});
    ASSERT_EQ(cropped.size(), 2u);
    EXPECT_EQ(cropped[0], rect(0, 3, 2, 5).front());
    EXPECT_EQ(cropped[1], rect(4, 3, 6, 5).front());
    auto frame = rect(0, 0, 10, 8);
    frame[0].holes.push_back(rect(2, 2, 6, 4).front().shell);
    const auto open = clip(frame, {4, 0, 10, 8});
    ASSERT_EQ(open.size(), 1u);
    EXPECT_TRUE(open.front().holes.empty());
    EXPECT_EQ(area(open), 44);
    EXPECT_TRUE(clip(frame, {2, 2, 6, 4}).empty());
    EXPECT_THROW((void)clip(frame, {1, 0, 1, 1}), std::invalid_argument);
    EXPECT_THROW((void)clip(frame, {0, 0, INFINITY, 1}), std::invalid_argument);
}

TEST(Boolean, IndependentCellMasksCheckAllFourOperations) {
    // Each bit represents a unit square, in rows from y=0 to y=3.
    const Polys frame{{{{0, 0}, {4, 0}, {4, 4}, {0, 4}}, {{{1, 1}, {3, 1}, {3, 3}, {1, 3}}}}};
    const Polys step{{{{0, 0}, {3, 0}, {3, 2}, {1, 2}, {1, 4}, {0, 4}}, {}}};
    constexpr unsigned a = 0b1111'1001'1001'1111, b = 0b0001'0001'0111'0111;
    auto check = [](const Polys &result, unsigned mask) {
        ASSERT_EQ(validate(result).issue, PolyIssue::none);
        EXPECT_EQ(area(result), std::popcount(mask));
        for (unsigned i = 0; i < 16; ++i) {
            EXPECT_EQ(contains(result, Point2{i % 4 + 0.5, i / 4 + 0.5}), bool(mask & (1u << i)))
                << i;
        }
    };
    check(intersection(frame, step), a & b);
    check(unite(frame, step), a | b);
    check(difference(frame, step), a & ~b);
    check(symmetric_difference(frame, step), a ^ b);
}

} // namespace
