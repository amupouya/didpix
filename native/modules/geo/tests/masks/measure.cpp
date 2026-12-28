#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <bit>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

TEST(Measure, EmptyAndSinglePixelUseHalfOpenBounds) {
    EXPECT_EQ(measure(Mask{{5, 0}, {}}), (MaskMetrics{0, {}}));
    EXPECT_EQ(measure(RLE{{5, 3}, Counts{15}}), (MaskMetrics{0, {}}));
    EXPECT_EQ(measure(RLE{{5, 3}, Counts{14, 1}}), (MaskMetrics{1, XYXY{4, 2, 5, 3}}));
    EXPECT_EQ(bounds(Mask{{3, 2}, Pixels{0, 1, 0, 0, 0, 0}}), (XYXY{1, 0, 2, 1}));
    EXPECT_THROW((void)measure(Mask{{1, 1}, Pixels{2}}), std::invalid_argument);
    EXPECT_THROW((void)area(RLE{{2, 1}, Counts{1}}), std::invalid_argument);
}

TEST(Measure, HolesAndRunsAcrossRows) {
    const Pixels ring{0, 1, 1, 1, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0};
    const MaskMetrics expected{8, XYXY{1, 0, 4, 3}};
    EXPECT_EQ(measure(Mask{{5, 3}, ring}), expected);
    EXPECT_EQ(measure(RLE{{5, 3}, Counts{1, 3, 2, 1, 1, 1, 2, 3, 1}}), expected);
    EXPECT_EQ(measure(RLE{{5, 3}, Counts{4, 2, 9}}), (MaskMetrics{2, XYXY{0, 0, 5, 2}}));
    EXPECT_EQ(measure(RLE{{5, 3}, Counts{3, 10, 2}}), (MaskMetrics{10, XYXY{0, 0, 5, 3}}));
}

TEST(Measure, CountsStayExactBeyondBinary64IntegerPrecision) {
    constexpr auto m = UINT32_MAX;
    constexpr auto n = std::uint64_t{m} * m;
    const Counts counts{0, n};
    const RLE full{{m, m}, counts};
    EXPECT_EQ(area(full), n);
    EXPECT_EQ(measure(full), (MaskMetrics{n, XYXY{0, 0, double(m), double(m)}}));
    EXPECT_EQ(measure(RLE{{m, m}, Counts{n - 1, 1}}),
              (MaskMetrics{1, XYXY{double(m - 1), double(m - 1), double(m), double(m)}}));
}

TEST(Measure, EveryThreeByThreeMaskMatchesPixelReference) {
    for (unsigned pattern = 0; pattern < 512; ++pattern) {
        Pixels pixels(9);
        unsigned lo_x = 3, lo_y = 3, hi_x = 0, hi_y = 0;
        for (unsigned i = 0; i < 9; ++i) {
            pixels[i] = (pattern >> i) & 1u;
            if (pixels[i]) {
                lo_x = std::min(lo_x, i % 3);
                lo_y = std::min(lo_y, i / 3);
                hi_x = std::max(hi_x, i % 3 + 1);
                hi_y = std::max(hi_y, i / 3 + 1);
            }
        }
        MaskMetrics want{static_cast<std::uint64_t>(std::popcount(pattern)), {}};
        if (pattern)
            want.bounds = XYXY{double(lo_x), double(lo_y), double(hi_x), double(hi_y)};
        const Mask dense{{3, 3}, pixels};
        const auto counts = encode(dense);
        const RLE compressed{{3, 3}, counts};
        EXPECT_EQ(measure(dense), want);
        EXPECT_EQ(measure(compressed), want);
        EXPECT_EQ(area(compressed), want.area);
        EXPECT_EQ(area(dense), want.area);
    }
}
} // namespace
