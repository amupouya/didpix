#include <didpix/buf.hpp>
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <vector>

namespace {

using namespace didpix::buf;
constexpr auto limit = std::numeric_limits<std::size_t>::max();

TEST(Batch, AppliesBothLimitsAndFixedOverhead) {
    EXPECT_EQ(batch_size(0, {0, 0}, limit, limit), 0u);
    EXPECT_EQ(batch_size(100, {12, 340}, 32, 20), 10u);
    EXPECT_EQ(batch_size(100, {7, 340}, 32, 20), 7u);
    EXPECT_EQ(batch_size(3, {7, 340}, 32, 20), 3u);
    EXPECT_EQ(batch_size(100, {12, 20}, 0, 20), 12u);
    EXPECT_THROW((void)batch_size(1, {0, 10}, 0), std::length_error);
    EXPECT_THROW((void)batch_size(1, {2, 20}, 1, 20), std::length_error);
    EXPECT_THROW((void)batch_size(1, {2, 0}, 0, 1), std::length_error);
}

TEST(Batch, LargeCountsDoNotRequireAFullSizeProduct) {
    EXPECT_EQ(batch_size(limit, {limit, limit}, limit), 1u);
    EXPECT_EQ(batch_size(limit, {limit, limit}, 0, limit), limit);
    EXPECT_EQ(batch_size(limit, {limit, limit}, 2, limit - 4), 2u);
    EXPECT_THROW((void)batch_size(limit, {limit, limit}, limit, 1), std::length_error);
}

TEST(Batch, MatchesAnIncrementalBudgetOracle) {
    for (std::size_t budget = 0; budget <= 64; ++budget) {
        for (std::size_t cost = 0; cost <= 12; ++cost) {
            for (std::size_t fixed = 0; fixed <= 5; ++fixed) {
                std::size_t rows = 0;
                for (auto used = fixed; rows < 8 && used + cost <= budget; used += cost) {
                    ++rows;
                }
                if (rows == 0) {
                    EXPECT_THROW((void)batch_size(20, {8, budget}, cost, fixed), std::length_error);
                } else {
                    EXPECT_EQ(batch_size(20, {8, budget}, cost, fixed), rows);
                }
            }
        }
    }
}

TEST(Workspace, VerifiesExactWorstCaseAndOverflow) {
    EXPECT_EQ(workspace_size(0, 64), 0u);
    EXPECT_EQ(workspace_size(1, 64), 64u);
    EXPECT_EQ(workspace_size(limit, 1), limit);
    EXPECT_THROW((void)workspace_size(limit, 2), std::overflow_error);
    EXPECT_THROW((void)workspace_size(1, 0), std::invalid_argument);
    EXPECT_THROW((void)workspace_size(0, 6), std::invalid_argument);
    EXPECT_THROW((void)workspace({}, 0, 3), std::invalid_argument);
    EXPECT_THROW((void)workspace({}, 1, 1), std::length_error);
    EXPECT_TRUE(workspace({}, 0, 8).empty());
}

TEST(Workspace, EveryStartingOffsetFitsWithWorstCaseSlack) {
    alignas(64) std::array<std::byte, 192> storage{};
    for (std::size_t offset = 0; offset < 64; ++offset) {
        auto buffer = std::span{storage}.subspan(offset, workspace_size(33, 64));
        const auto part = workspace(buffer, 33, 64);
        EXPECT_EQ(part.data(), storage.data() + (offset ? 64 : 0));
        EXPECT_EQ(part.size(), 33u);
        EXPECT_EQ(reinterpret_cast<std::uintptr_t>(part.data()) % 64, 0u);
    }
    const auto aligned = std::span{storage}.first(33);
    EXPECT_EQ(workspace(aligned, 33, 64).data(), storage.data());
    EXPECT_THROW((void)workspace(std::span{storage}.subspan(1, 95), 33, 64), std::length_error);
    EXPECT_TRUE(std::ranges::all_of(storage, [](auto b) { return b == std::byte{}; }));
}

TEST(Batch, ProcessesAnUnevenDatasetWithinCallerStorage) {
    constexpr std::size_t count = 100003;
    constexpr Limits budget{4096, 4096};
    constexpr auto cost = sizeof(std::uint32_t) * 2;
    std::vector<std::uint32_t> input(count), result(count + 1, 0);
    for (std::size_t i = 0; i < count; ++i) {
        input[i] = static_cast<std::uint32_t>(i + 1);
    }
    auto destination = output(std::span{result}, count);
    std::size_t offset = 0, batches = 0;
    while (offset < count) {
        const auto rows = batch_size(count - offset, budget, cost);
        ASSERT_GT(rows, 0u);
        auto in = slice(std::span<const std::uint32_t>{input}, offset, rows);
        auto out = slice(destination, offset, rows);
        check_batch(in, out);
        ASSERT_LE(in.size_bytes() + out.size_bytes(), budget.bytes);
        std::ranges::transform(in, out.begin(), [](auto value) { return value * 2; });
        offset += rows;
        ++batches;
    }
    EXPECT_EQ(batches, 196u);
    EXPECT_EQ(result.back(), 0u);
    for (std::size_t i = 0; i < count; ++i) {
        ASSERT_EQ(result[i], 2 * (i + 1));
    }
}

} // namespace
