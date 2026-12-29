#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

template <std::size_t N>
struct Buffers {
    std::array<std::size_t, N> indices{};
    std::array<std::uint8_t, N> keep{};
    std::array<PathRange, N> pending{};

    SimplifyScratch scratch() { return {keep, pending}; }
};

TEST(Simplify, StrictToleranceAndFirstFarthestTie) {
    const std::array path{Point2{}, Point2{1, 0.25}, Point2{2, 0}};
    Buffers<3> b;
    ASSERT_EQ(simplify(path, 0.25, b.indices, b.scratch()), 2u);
    EXPECT_EQ(b.indices[0], 0u);
    EXPECT_EQ(b.indices[1], 2u);
    ASSERT_EQ(simplify(path, 0.125, b.indices, b.scratch()), 3u);
    EXPECT_EQ(b.indices[1], 1u);
    Buffers<4> tied;
    const std::array ridge{Point2{}, Point2{1, 1}, Point2{2, 1}, Point2{3, 0}};
    ASSERT_EQ(simplify(ridge, 0.5, tied.indices, tied.scratch()), 3u);
    EXPECT_EQ(tied.indices[1], 1u);
}

TEST(Simplify, BacktrackingAndCoincidentEndpoints) {
    Buffers<3> b;
    const std::array back{Point2{}, Point2{3, 0}, Point2{1, 0}};
    EXPECT_EQ(simplify(back, 1, b.indices, b.scratch()), 3u);
    const std::array loop{Point2{}, Point2{3, 0}, Point2{}};
    EXPECT_EQ(simplify(loop, 2, b.indices, b.scratch()), 3u);
    EXPECT_EQ(simplify(loop, 3, b.indices, b.scratch()), 2u);
    const std::array straight{Point2{}, Point2{1, 3}, Point2{7, 21}};
    EXPECT_EQ(simplify(straight, 0, b.indices, b.scratch()), 2u);
}

TEST(Simplify, GapsAndSpatialDeviationsKeepSourceIndices) {
    Buffers<7> b;
    const std::array path{
        Point3{},        Point3{1, 0, 1}, Point3{2, 0, 0}, Point3{0, Limits::quiet_NaN(), 0},
        Point3{4, 0, 0}, Point3{5, 0, 0}, Point3{6, 0, 0}};
    const std::array<std::uint8_t, 7> mask{1, 1, 1, 0, 1, 1, 1};
    ASSERT_EQ(simplify(path, 0.5, b.indices, b.scratch(), mask), 5u);
    EXPECT_EQ(b.indices[2], 2u);
    EXPECT_EQ(b.indices[3], 4u);
    EXPECT_EQ(b.indices[4], 6u);
    EXPECT_EQ(b.keep, (std::array<std::uint8_t, 7>{1, 1, 1, 0, 1, 0, 1}));
}

TEST(Simplify, EveryRemovedVertexRespectsItsOwnChord) {
    std::array path{Point2{0, 0},   Point2{1, 0.1}, Point2{2, 0}, Point2{3, 2},
                    Point2{4, 2.1}, Point2{5, 2},   Point2{6, 0}};
    Buffers<7> b;
    // At 2.1 the first split is vertex 4, so it remains even though it
    // would be close to a chord joining vertices 3 and 5.
    ASSERT_EQ(simplify(path, 0.2, b.indices, b.scratch()), 6u);
    EXPECT_EQ(b.keep, (std::array<std::uint8_t, 7>{1, 0, 1, 1, 1, 1, 1}));
    path[4].y = 1.9;
    const auto count = simplify(path, 0.2, b.indices, b.scratch());
    ASSERT_EQ(count, 5u);
    EXPECT_EQ(b.keep, (std::array<std::uint8_t, 7>{1, 0, 1, 1, 0, 1, 1}));
    for (std::size_t j = 1; j < count; ++j) {
        const auto first = b.indices[j - 1], last = b.indices[j];
        ASSERT_LT(first, last);
        const auto a = path[first], z = path[last];
        const double dx = z.x - a.x, dy = z.y - a.y;
        for (auto i = first + 1; i < last; ++i) {
            const double x = path[i].x - a.x, y = path[i].y - a.y;
            const double dot = x * dx + y * dy;
            ASSERT_GE(dot, 0);
            ASSERT_LE(dot, dx * dx + dy * dy);
            EXPECT_LE(std::abs(x * dy - y * dx) / std::hypot(dx, dy), 0.2);
        }
    }
}

TEST(Simplify, RejectsInvalidWorkspaceAndTolerance) {
    Buffers<2> b;
    const std::array path{Point2{}, Point2{1, 2}};
    EXPECT_EQ(simplify(std::span<const Point2>{}, 0, {}, {}), 0u);
    for (double bad : {-1., Limits::infinity(), Limits::quiet_NaN()}) {
        EXPECT_THROW((void)simplify(path, bad, b.indices, b.scratch()), std::invalid_argument);
    }
    EXPECT_THROW((void)simplify(path, 0, b.indices, {b.keep, {}}), std::invalid_argument);
    EXPECT_THROW((void)simplify(path, 0, b.indices, b.scratch(), b.keep), std::invalid_argument);
    EXPECT_THROW((void)simplify(path, 0, {}, b.scratch()), std::invalid_argument);
}

} // namespace
