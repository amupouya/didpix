#include <didpix/buf.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <type_traits>

namespace {

using namespace didpix::buf;
constexpr auto limit = std::numeric_limits<std::size_t>::max();

TEST(Size, ExactArithmeticAtTheLimit) {
    static_assert(bytes<std::uint32_t>(4) == 16);
    EXPECT_EQ(add(limit - 7, 7), limit);
    EXPECT_EQ(mul(limit, 1), limit);
    EXPECT_EQ(mul(limit, 0), 0u);
    EXPECT_EQ(mul(0, limit), 0u);
    EXPECT_EQ(bytes<std::uint16_t>(limit / 2), limit - 1);
    EXPECT_THROW((void)add(limit, 1), std::overflow_error);
    EXPECT_THROW((void)mul(limit / 2 + 1, 2), std::overflow_error);
    EXPECT_THROW((void)bytes<std::uint32_t>(limit / 4 + 1), std::overflow_error);
}

TEST(Size, ScalarEmptyAndOverflowingShapes) {
    EXPECT_EQ(elements({}), 1u);
    EXPECT_EQ(elements(std::array<std::size_t, 3>{480, 640, 3}), 921600u);
    EXPECT_EQ(elements(std::array<std::size_t, 3>{limit, 2, 0}), 0u);
    EXPECT_THROW((void)elements(std::array<std::size_t, 2>{limit, 2}), std::overflow_error);
}

TEST(Size, RoundingHandlesAnAlignedMaximumWithoutAddingPadding) {
    EXPECT_EQ(align_up(0, 64), 0u);
    EXPECT_EQ(align_up(33, 32), 64u);
    EXPECT_EQ(align_up(limit, 1), limit);
    EXPECT_EQ(align_up(limit - 7, 8), limit - 7);
    EXPECT_THROW((void)align_up(limit, 8), std::overflow_error);
    EXPECT_THROW((void)align_up(0, 0), std::invalid_argument);
    EXPECT_THROW((void)align_up(8, 3), std::invalid_argument);
}

TEST(Range, SliceAliasesOnlyTheRequestedElements) {
    std::array data{10, 20, 30, 40};
    auto part = slice(std::span{data}, 1, 2);
    ASSERT_EQ(part.size(), 2u);
    EXPECT_EQ(part.data(), &data[1]);
    part.back() = 50;
    EXPECT_EQ(data, (std::array{10, 20, 50, 40}));
    const auto read = slice(std::span<const int>{data}, 0, 4);
    static_assert(std::is_same_v<decltype(read.front()), const int &>);
    EXPECT_EQ(read.back(), 40);
}

TEST(Range, ChecksBoundsBeforeAddingOffsets) {
    int data[3]{};
    EXPECT_TRUE(slice(std::span{data}, 3, 0).empty());
    EXPECT_TRUE(slice(std::span<int>{}, 0, 0).empty());
    EXPECT_THROW((void)slice(std::span{data}, 4, 0), std::out_of_range);
    EXPECT_THROW((void)slice(std::span{data}, 1, limit), std::out_of_range);
    EXPECT_THROW((void)slice(std::span{data}, limit, 2), std::out_of_range);
}

} // namespace
