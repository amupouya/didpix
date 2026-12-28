#include <didpix/io/range.hpp>
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace didpix::io {

constexpr auto max_offset = std::numeric_limits<std::uint64_t>::max();

TEST(Range, LastByteAndEmptySuffix) {
    const Range tail(max_offset - 9, 9);
    EXPECT_EQ(tail.end(), max_offset);
    EXPECT_EQ(tail.sub(9, 0), Range(max_offset, 0));
    EXPECT_EQ(tail.sub(1, 8).sub(7, 1), Range(max_offset - 1, 1));
    EXPECT_THROW(Range(max_offset, 1), std::overflow_error);
    EXPECT_THROW((void)tail.sub(10, 0), std::out_of_range);
    EXPECT_THROW((void)tail.sub(1, max_offset), std::out_of_range);
    EXPECT_THROW((void)tail.count(8), std::length_error);
    EXPECT_EQ(tail.count(9), 9u);
}

TEST(Range, SignedExtremes) {
    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    EXPECT_EQ(position(max_offset, 0, min, Origin::end), max_offset / 2);
    EXPECT_EQ(position(max_offset, std::uint64_t{1} << 63, min, Origin::current), 0u);
    EXPECT_THROW((void)position(max_offset, 1, min, Origin::current), std::out_of_range);
    EXPECT_THROW((void)position(max_offset, 0, 1, Origin::end), std::out_of_range);
    EXPECT_THROW((void)position(0, 0, 0, static_cast<Origin>(88)), std::invalid_argument);
}

TEST(Range, ExhaustSmallWindows) {
    for (int n = 0; n < 18; ++n) {
        for (int start = 0; start <= n; ++start) {
            for (int delta = -20; delta <= 20; ++delta) {
                const int end = start + delta;
                if (end < 0 || end > n) {
                    EXPECT_THROW((void)position(n, start, delta, Origin::current),
                                 std::out_of_range);
                } else {
                    EXPECT_EQ(position(n, start, delta, Origin::current),
                              static_cast<std::uint64_t>(end));
                }
            }
        }
    }
}

} // namespace didpix::io
