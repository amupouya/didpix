#include <didpix/geo/pred.hpp>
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
    for (int x = -5; x <= 5; ++x) {
        for (int y = -5; y <= 5; ++y) {
            const int det = 4 * y - 2 * x;
            EXPECT_EQ(orientation({}, {4, 2}, {double(x), double(y)}), (det > 0) - (det < 0));
            EXPECT_EQ(coplanar({}, {1, 0, 2}, {0, 1, -1}, {double(x), double(y), 3}),
                      2 * x - y == 3);
        }
    }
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
}

} // namespace

TEST(Signs, DegenerateAndSignedVolumes) {
    using namespace didpix::geo;
    Point3 a{}, b{1, 0, 0}, c{0, 1, 0}, d{0, 0, 1};
    EXPECT_EQ(side(a, b, c, d), 1);
    EXPECT_EQ(side(a, c, b, d), -1);
    EXPECT_EQ(side(a, b, c, c), 0);
    EXPECT_TRUE(right_angle({5, 5}, {2, 2}, {-1, 5}));
    EXPECT_FALSE(right_angle({}, {}, {1, 2}));
    EXPECT_FALSE(right_angle({1, 1}, {}, {1, -1.0000000000000002}));
    EXPECT_THROW((void)turn({NAN, 0}, {}, {}), std::invalid_argument);
    EXPECT_THROW((void)side(a, b, c, {INFINITY, 0, 0}), std::invalid_argument);
}
