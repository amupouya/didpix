#include <didpix/scene/clock.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>

namespace didpix::scene {

TEST(Clock, RationalTimeWithoutFrameDrift) {
    Clock rate(1001, 30000, -17);
    std::array<Time, 5> ticks{-1, 0, 1, 3, 30000}, out{};
    rate.stamp(ticks, out);
    EXPECT_EQ(out, (std::array<Time, 5>{-33366684, -17, 33366650, 100099983, 1000999999983}));
    EXPECT_EQ(Clock(1, 2000000000).stamp(-3), -2);
    EXPECT_EQ(Clock(1, 2000000000).stamp(1), 1);
    EXPECT_THROW(rate.stamp(ticks, ticks), std::invalid_argument);
}

TEST(Clock, ExtremesBeforeAndAfterOffset) {
    constexpr auto lo = std::numeric_limits<Time>::min(), hi = std::numeric_limits<Time>::max();
    EXPECT_EQ(gap(lo, hi), std::numeric_limits<std::uint64_t>::max());
    EXPECT_EQ(Clock().stamp(lo), lo);
    EXPECT_EQ(Clock().stamp(hi), hi);
    EXPECT_EQ(Clock(2, 1000000000, lo).stamp(hi), hi - 1);
    EXPECT_THROW((void)Clock(1, 1000000000, 1).stamp(hi), std::overflow_error);
    EXPECT_THROW((void)Clock(1, 1).stamp(lo), std::overflow_error);
    EXPECT_THROW(Clock(1, 0), std::invalid_argument);
    EXPECT_THROW(Clock(0, 1), std::invalid_argument);
}

TEST(Clock, BatchRoundingAndWideIntermediateFallback) {
    constexpr auto hi = std::numeric_limits<Time>::max();
    constexpr auto lo = std::numeric_limits<Time>::min();
    const std::array<Time, 7> ticks{lo, -3, -1, 0, 1, 3, hi};
    std::array<Time, 7> results;
    Clock(1, 2000000000).stamp(ticks, results);
    EXPECT_EQ(results, (std::array<Time, 7>{lo / 2, -2, -1, 0, 1, 2, hi / 2 + 1}));
    Clock().stamp(ticks, results);
    EXPECT_EQ(results, ticks);
    // n * 10^9 overflows uint64 even though the final time is representable.
    const Clock wide(1, 3000000001u, 37);
    wide.stamp(ticks, results);
    for (std::size_t i = 0; i < ticks.size(); ++i) {
        EXPECT_EQ(results[i], wide.stamp(ticks[i]));
    }
    EXPECT_THROW(Clock(1, 1000000000, 1).stamp(ticks, results), std::overflow_error);
    EXPECT_THROW(Clock(1, 1000000000, -1).stamp(ticks, results), std::overflow_error);
    const std::array<Time, 2> frames{hi, hi - 1};
    std::array<Time, 2> late;
    Clock(2, 1000000000, lo).stamp(frames, late);
    EXPECT_EQ(late[0], hi - 1);
    EXPECT_EQ(late[1], hi - 3);
}
} // namespace didpix::scene
