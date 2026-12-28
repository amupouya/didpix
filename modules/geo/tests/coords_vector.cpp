#include <didpix/geo/coords.hpp>
#include <gtest/gtest.h>
#include <limits>

namespace {

using namespace didpix::geo;

TEST(Vectors, PositionAndDisplacementHaveDistinctSemantics) {
    constexpr Point3 a{3, 5, 8}, b{1, 1, 1};
    static_assert(a - b == Vec3{2, 4, 7});
    EXPECT_EQ(b + (a - b), a);
    EXPECT_DOUBLE_EQ(norm(Vec2{3, 4}), 5);
    EXPECT_DOUBLE_EQ(norm(Vec3{2, 3, 6}), 7);
    EXPECT_EQ(dot(Vec3{1, 2, 3}, Vec3{4, 5, 6}), 32);
    EXPECT_EQ(cross(Vec3{1, 0, 0}, Vec3{0, 1, 0}), (Vec3{0, 0, 1}));
    EXPECT_EQ(cross(Vec2{2, 1}, Vec2{3, 4}), 5);
}

TEST(Vectors, NormalizationHandlesExtremeScales) {
    const double high = std::numeric_limits<double>::max();
    const double low = std::numeric_limits<double>::denorm_min();
    EXPECT_NEAR(unit(Vec2{high, high}).x, std::sqrt(0.5), 1e-15);
    EXPECT_EQ(unit(Vec3{0, low, 0}), (Vec3{0, 1, 0}));
    EXPECT_THROW((void)unit(Vec2{}), std::invalid_argument);
    EXPECT_THROW((void)unit(Vec3{NAN, 0, 1}), std::invalid_argument);
    EXPECT_THROW((void)norm(Vec2{high, high}), std::range_error);
}

TEST(PresenceContract, RejectsInvalidFlagsAndIndices) {
    const std::uint8_t flags[]{1, 0, 2};
    EXPECT_TRUE(present({}, 3));
    EXPECT_FALSE(present(flags, 1));
    EXPECT_THROW((void)present(flags, 2), std::invalid_argument);
    EXPECT_THROW((void)present(flags, 3), std::out_of_range);
}

} // namespace
