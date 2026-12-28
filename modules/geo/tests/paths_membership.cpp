#include <didpix/geo/paths.hpp>
#include <gtest/gtest.h>
#include <array>

namespace {

using namespace didpix::geo;

TEST(Membership, EndpointsAndPointSegments) {
    EXPECT_TRUE(on_segment(Segment2{{0, 0}, {4, 0}}, {4, 0}));
    EXPECT_FALSE(on_segment(Segment2{{0, 0}, {4, 0}}, {5, 0}));
    EXPECT_TRUE(on_segment(Segment3{{1, 2, 3}, {1, 2, 3}}, {1, 2, 3}));
    EXPECT_FALSE(on_segment(Segment3{{1, 2, 3}, {1, 2, 3}}, {1, 2, 4}));
    std::array<std::uint8_t, 2> flags{};
    on_segment(std::array<Segment3, 2>{}, std::array{Point3{}, Point3{1, 2, 3}}, flags);
    EXPECT_EQ(flags[0], 1);
    EXPECT_EQ(flags[1], 0);
    on_segment(std::array<Segment2, 2>{}, std::array{Point2{}, Point2{0, 2}}, flags);
    EXPECT_EQ(flags[0], 1);
    EXPECT_EQ(flags[1], 0);
}

} // namespace
