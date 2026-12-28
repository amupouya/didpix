#include <didpix/buf.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <vector>

namespace {

using namespace didpix::buf;

TEST(Alias, MatchesAnIndependentByteMembershipTableForAllSubranges) {
    std::array<std::byte, 12> storage{};
    const auto all = std::span{storage};
    for (std::size_t a = 0; a <= all.size(); ++a) {
        for (std::size_t b = a; b <= all.size(); ++b) {
            const auto first = all.subspan(a, b - a);
            std::array<bool, 12> occupied{};
            for (std::size_t i = a; i < b; ++i) {
                occupied[i] = true;
            }
            for (std::size_t c = 0; c <= all.size(); ++c) {
                for (std::size_t d = c; d <= all.size(); ++d) {
                    bool shared = false;
                    for (std::size_t i = c; i < d; ++i) {
                        shared |= occupied[i];
                    }
                    EXPECT_EQ(overlaps(first, all.subspan(c, d - c)), shared);
                }
            }
        }
    }
}

TEST(Alias, CrossTypeContactDetectsASingleSharedByte) {
    std::uint32_t words[3]{};
    const auto all = std::span{words};
    const auto middle = all.subspan<1, 1>();
    const auto raw = std::as_bytes(all);
    EXPECT_FALSE(overlaps(middle, raw.first<4>()));
    EXPECT_TRUE(overlaps(middle, raw.first<5>()));
    EXPECT_TRUE(overlaps(raw.last<5>(), middle));
    EXPECT_FALSE(overlaps(raw.last<4>(), middle));
    EXPECT_THROW(disjoint(raw, all), std::invalid_argument);
    EXPECT_NO_THROW(disjoint(std::span<const int>{}, raw));
}

TEST(Alias, IndependentAllocationsDoNotOverlap) {
    std::vector<int> a(8192), b(8192);
    EXPECT_FALSE(overlaps(std::span{a}, std::span{b}));
    EXPECT_FALSE(overlaps(std::span{b}, std::span{a}));
}

TEST(Alias, FootprintIncludesGapsAndExcludesTheUnusedTail) {
    int data[16]{};
    const auto all = std::span{data};
    View<int, 2> padded(all, {2, 3}, {6, 1});
    EXPECT_TRUE(overlaps(padded.footprint(), all.subspan(4, 1)));
    EXPECT_FALSE(overlaps(padded.footprint(), all.subspan(9)));
}

template <class T>
concept Writable = requires(std::span<T> span) {
    output(span, 1);
    check_batch(std::span<const int>{}, span);
};

TEST(Output, RestrictsWritableCapacityWithoutTouchingTheTail) {
    static_assert(Writable<int> && !Writable<const int>);
    std::array data{10, 20, 30, 40};
    auto part = output(std::span{data}, 2);
    ASSERT_EQ(part.size(), 2u);
    part.back() = 50;
    EXPECT_TRUE(output(std::span{data}, 0).empty());
    EXPECT_THROW((void)output(std::span{data}, 5), std::length_error);
    EXPECT_EQ(data, (std::array{10, 50, 30, 40}));
}

TEST(Output, ExactBatchRejectsMismatchedAndAliasedDestinations) {
    std::array data{1, 2, 3, 4};
    const auto input = std::span<const int>{data}.first(2);
    const auto out = std::span{data};
    EXPECT_NO_THROW(check_batch(input, out.last(2)));
    EXPECT_NO_THROW(check_batch(std::span<const double>{}, std::span<int>{}));
    EXPECT_THROW(check_batch(input, out), std::invalid_argument);
    EXPECT_THROW(check_batch(input, out.first(2)), std::invalid_argument);
    EXPECT_THROW(check_batch(input, out.subspan(1, 2)), std::invalid_argument);
    EXPECT_EQ(data, (std::array{1, 2, 3, 4}));
}

} // namespace
