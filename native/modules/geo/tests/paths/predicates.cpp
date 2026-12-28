#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {
using namespace didpix::geo;
using Limits = std::numeric_limits<double>;

TEST(Predicates, ExactSignsAcrossExponentRange) {
    const Point2 b{134217728, 134217727}, c{134217729, 134217728};
    EXPECT_EQ(orientation({}, b, c), 1);
    EXPECT_EQ(orientation({}, c, b), -1);
    for (double x : {Limits::denorm_min(), Limits::min(), 1., Limits::max()}) {
        EXPECT_EQ(orientation({}, {x, 0}, {0, x}), 1);
        EXPECT_TRUE(coplanar({}, {x, 0, 0}, {0, x, 0}, {x, x, 0}));
        EXPECT_FALSE(coplanar({}, {x, 0, 0}, {0, x, 0}, {0, 0, x}));
    }
    EXPECT_EQ(orientation({}, {-Limits::max(), 0}, {0, Limits::denorm_min()}), -1);
    EXPECT_FALSE(coplanar({}, {Limits::max(), 0, 0}, {0, 1, 0}, {0, 0, Limits::denorm_min()}));
}

TEST(Predicates, IntegerReference) {
    for (int x = -5; x <= 5; ++x)
        for (int y = -5; y <= 5; ++y) {
            const int det = 4 * y - 2 * x;
            EXPECT_EQ(orientation({}, {4, 2}, {double(x), double(y)}), (det > 0) - (det < 0));
            EXPECT_EQ(coplanar({}, {1, 0, 2}, {0, 1, -1}, {double(x), double(y), 3}),
                      2 * x - y == 3);
        }
}

TEST(Predicates, ClosedMembershipIncludesPointSegments) {
    const Segment2 s{{0, 0}, {4, 0}};
    EXPECT_TRUE(on_segment(s, {4, 0}));
    EXPECT_TRUE(collinear(s.a, s.b, {5, 0}));
    EXPECT_FALSE(on_segment(s, {5, 0}));
    EXPECT_TRUE(on_segment(Segment3{{1, 2, 3}, {1, 2, 3}}, {1, 2, 3}));
    EXPECT_FALSE(on_segment(Segment3{{1, 2, 3}, {1, 2, 3}}, {1, 2, 4}));
    EXPECT_FALSE(collinear(Point3{}, Point3{0, 1, 0}, Point3{0, 1, 1}));
    EXPECT_THROW((void)orientation({}, {}, {0, Limits::infinity()}), std::invalid_argument);
}
TEST(Predicates, AlignedOutputsAndGuards) {
    const std::array a{Point2{}, Point2{}}, b{Point2{4, 0}, Point2{4, 0}},
        c{Point2{1, 2}, Point2{5, 0}};
    std::array<int, 4> out{7, 7, 7, 7};
    orientation(a, b, c, std::span(out).subspan(1, 2));
    EXPECT_EQ(out, (std::array{7, 1, 0, 7}));
    EXPECT_THROW(orientation(a, b, c, out), std::invalid_argument);
    std::array<std::uint8_t, 2> flags{};
    collinear(a, b, c, flags);
    EXPECT_EQ(flags[1], 1);
    const std::array spatial{Point3{}, Point3{1, 2, 3}};
    coplanar(spatial, spatial, spatial, spatial, flags);
    EXPECT_EQ(flags[0], 1);
    collinear(spatial, spatial, spatial, flags);
    EXPECT_EQ(flags[1], 1);
    on_segment(std::array<Segment3, 2>{}, spatial, flags);
    EXPECT_EQ(flags[1], 0);
    on_segment(std::array<Segment2, 2>{}, a, flags);
    EXPECT_EQ(flags[1], 1);
}
} // namespace
