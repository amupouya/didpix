#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

TEST(Validate, SizeAndBinaryValuesAreIndependent) {
    const Pixels data{0, 1, 1, 0, 1, 0};
    EXPECT_EQ(validate(Mask{{3, 2}, data}), MaskIssue::none);
    EXPECT_EQ(validate(Mask{{2, 2}, data}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(Mask{{3, 3}, data}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(Mask{{2, 1}, Pixels{1, 255}}), MaskIssue::nonbinary);
    EXPECT_EQ(validate(Mask{{1, 1}, Pixels{2}}), MaskIssue::nonbinary);
}

TEST(Validate, CanonicalRunsAndEmptyDimensions) {
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{0, 6}}), MaskIssue::none);
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{6}}), MaskIssue::none);
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{1, 0, 5}}), MaskIssue::zero_run);
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{6, 0}}), MaskIssue::zero_run);
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{1, 4}}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(RLE{{3, 2}, Counts{1, 6}}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(RLE{{0, 5}, {}}), MaskIssue::none);
    EXPECT_EQ(validate(Mask{{7, 0}, {}}), MaskIssue::none);
    EXPECT_EQ(validate(RLE{{0, 0}, Counts{0}}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(RLE{{1, 1}, {}}), MaskIssue::size_mismatch);
}

TEST(Validate, OverflowingRunSumsCannotWrapIntoValidLengths) {
    constexpr auto m = std::numeric_limits<std::uint32_t>::max();
    constexpr auto n = std::uint64_t{m} * m;
    EXPECT_EQ(validate(RLE{{m, m}, Counts{0, n}}), MaskIssue::none);
    EXPECT_EQ(validate(RLE{{m, m}, Counts{n - 1, 2}}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(RLE{{1, 1}, Counts{1, UINT64_MAX, 1}}), MaskIssue::size_mismatch);
    EXPECT_EQ(validate(Mask{{m, m}, {}}), MaskIssue::size_mismatch);
}
} // namespace
