#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

TEST(Boolean, OverlappingInstancesStayIndependent) {
    const Pixels a{1, 1, 1, 0, 0, 1, 0, 0}, b{0, 1, 1, 0, 0, 1, 1, 1};
    const auto before_a = a, before_b = b;
    const Mask left{{4, 2}, a}, right{{4, 2}, b};
    EXPECT_EQ(combine_runs(left, right, MaskOp::intersection), (Counts{1, 2, 2, 1, 2}));
    EXPECT_EQ(combine_runs(left, right, MaskOp::unite), (Counts{0, 3, 2, 3}));
    EXPECT_EQ(combine_runs(left, right, MaskOp::difference), (Counts{0, 1, 7}));
    EXPECT_EQ(combine_runs(left, right, MaskOp::symmetric_difference), (Counts{0, 1, 5, 2}));
    EXPECT_EQ(complement_runs(left), (Counts{3, 2, 1, 2}));
    EXPECT_EQ(a, before_a);
    EXPECT_EQ(b, before_b);
}

TEST(Boolean, CanonicalRunsStaySmallOnHugeGrids) {
    constexpr MaskSize size{UINT32_MAX, UINT32_MAX};
    constexpr auto n = std::uint64_t{UINT32_MAX} * UINT32_MAX;
    const Counts x{0, n - 1, 1}, y{1, n - 1};
    const RLE a{size, x}, b{size, y};
    EXPECT_EQ(combine_runs(a, b, MaskOp::unite, 2), (Counts{0, n}));
    EXPECT_EQ(combine_runs(a, b, MaskOp::intersection, 3), (Counts{1, n - 2, 1}));
    EXPECT_EQ(combine_runs(a, b, MaskOp::symmetric_difference, 4), (Counts{0, 1, n - 2, 1}));
    EXPECT_EQ(complement_runs(a, 2), (Counts{n - 1, 1}));
    EXPECT_THROW((void)combine_runs(a, b, MaskOp::unite, 1), std::length_error);
    EXPECT_THROW((void)complement_runs(a, 1), std::length_error);
    EXPECT_TRUE(combine_runs(Mask{{0, 2}, {}}, RLE{{0, 2}, {}}, MaskOp::difference, 0).empty());
}

TEST(Boolean, InvalidContractsLeaveDestinationUntouched) {
    Pixels source{0, 1, 0, 1}, out(4, 77);
    const Mask a{{2, 2}, source};
    EXPECT_THROW(combine(a, Mask{{4, 1}, source}, MaskOp::unite, out), std::invalid_argument);
    EXPECT_THROW(combine(a, a, MaskOp::intersection, source), std::invalid_argument);
    EXPECT_THROW(complement(a, source), std::invalid_argument);
    EXPECT_THROW(combine(a, a, static_cast<MaskOp>(42), out), std::invalid_argument);
    EXPECT_THROW(combine(a, a, MaskOp::difference, std::span(out).first(3)), std::invalid_argument);
    EXPECT_THROW(combine(a, RLE{{2, 2}, Counts{3}}, MaskOp::unite, out), std::invalid_argument);
    EXPECT_THROW(complement(Mask{{2, 2}, Pixels{1, 1, 0, 2}}, out), std::invalid_argument);
    EXPECT_THROW((void)combine_runs(a, Mask{{4, 1}, source}, MaskOp::unite), std::invalid_argument);
    EXPECT_EQ(out, Pixels(4, 77));
    EXPECT_EQ(source, (Pixels{0, 1, 0, 1}));
}

Pixels bits(unsigned pattern) {
    Pixels result(6);
    for (unsigned i = 0; i < 6; ++i)
        result[i] = (pattern >> i) & 1u;
    return result;
}

TEST(Boolean, ExhaustiveTwoByThreeBitsetOracleForAllStoragePairs) {
    for (unsigned x = 0; x < 64; ++x) {
        const auto a = bits(x);
        const Mask left{{3, 2}, a};
        const auto ac = encode(left);
        const std::array<MaskView, 2> first{left, RLE{left.size, ac}};
        Pixels output(6);
        for (auto view : first) {
            complement(view, output);
            ASSERT_EQ(output, bits(~x));
            ASSERT_EQ(complement_runs(view), encode({left.size, bits(~x)}));
        }
        for (unsigned y = 0; y < 64; ++y) {
            const auto b = bits(y);
            const Mask right{{3, 2}, b};
            const auto bc = encode(right);
            const std::array<MaskView, 2> second{right, RLE{right.size, bc}};
            for (auto [op, pattern] :
                 {std::pair{MaskOp::intersection, x & y}, std::pair{MaskOp::unite, x | y},
                  std::pair{MaskOp::difference, x & ~y},
                  std::pair{MaskOp::symmetric_difference, x ^ y}}) {
                const auto want = bits(pattern);
                const auto counts = encode({left.size, want});
                for (auto l : first)
                    for (auto r : second) {
                        combine(l, r, op, output);
                        ASSERT_EQ(output, want);
                        ASSERT_EQ(combine_runs(l, r, op), counts);
                    }
            }
        }
    }
}
} // namespace
