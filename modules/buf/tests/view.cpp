#include <didpix/buf.hpp>
#include <gtest/gtest.h>

#include <array>
#include <cstdlib>
#include <limits>
#include <memory>
#include <numeric>
#include <set>
#include <type_traits>
#include <vector>

namespace {

using namespace didpix::buf;
using Matrix = View<int, 2>;
using Read = View<const int, 2>;

TEST(Storage, VerifiesByteCapacityAndAddressBeforeTypedAccess) {
    alignas(64) std::array<std::byte, 65> storage{};
    EXPECT_NO_THROW(check_storage(storage, 65, 64));
    EXPECT_NO_THROW(check_storage({}, 0, 64));
    EXPECT_THROW(check_storage(storage, 66), std::length_error);
    EXPECT_THROW(check_storage(storage, 0, 3), std::invalid_argument);
    EXPECT_THROW(check_storage(std::span{storage}.subspan(1), 64, 64), std::invalid_argument);
}

TEST(View, CompactLayoutIsBorrowedAndMetadataIsCopied) {
    std::array data{10, 11, 12, 13, 14, 15, 16};
    Matrix::Shape shape{2, 3};
    Matrix v(std::span{data}, shape);
    shape[0] = 9;
    EXPECT_EQ(v.shape(), (Matrix::Shape{2, 3}));
    EXPECT_EQ(v.strides(), (Matrix::Strides{3, 1}));
    EXPECT_EQ(v.flat().size(), 6u);
    EXPECT_EQ(v.flat().data(), data.data());
    EXPECT_EQ(&v.at({1, 2}), &data[5]);
    v.at({0, 2}) = 44;
    EXPECT_EQ(data[2], 44);
    EXPECT_THROW((void)v.at({0, 3}), std::out_of_range);
    EXPECT_THROW((void)v.at({2, 0}), std::out_of_range);
}

TEST(View, ReadOnlyAccessCannotEscalateOrBorrowATemporaryContainer) {
    static_assert(!std::is_constructible_v<Matrix, std::span<const int>, Matrix::Shape>);
    static_assert(!std::is_constructible_v<Read, std::vector<int> &&, Read::Shape>);
    static_assert(std::is_same_v<decltype(std::declval<Read>().at({})), const int &>);
    const std::array data{7, 9};
    Read repeat(std::span{data}, {3, 2}, {0, 1});
    EXPECT_EQ(repeat.size(), 6u);
    EXPECT_EQ(repeat.footprint().size(), 2u);
    EXPECT_EQ(&repeat.at({2, 1}), &data[1]);
    EXPECT_THROW((void)repeat.flat(), std::invalid_argument);
}

TEST(View, OwnerRetainedAcrossDeferredUse) {
    auto owner = std::make_shared<const std::array<int, 2>>(std::array{8, 11});
    std::weak_ptr lifetime = owner;
    {
        auto operation = [keep = owner] { return Read(std::span{*keep}, {1, 2}).at({0, 1}); };
        owner.reset();
        EXPECT_FALSE(lifetime.expired());
        EXPECT_EQ(operation(), 11);
    }
    EXPECT_TRUE(lifetime.expired());
}

TEST(View, PaddedReversedRowsKeepSentinels) {
    std::array data{99, 1, 2, 3, 99, 4, 5, 6, 99};
    Matrix v(std::span{data}, {2, 3}, {-4, 1}, 5);
    EXPECT_FALSE(v.contiguous());
    EXPECT_EQ(v.footprint().data(), &data[1]);
    EXPECT_EQ(v.footprint().size(), 7u);
    EXPECT_EQ(v.at({0, 2}), 6);
    v.at({1, 0}) = 22;
    EXPECT_EQ(data, (std::array{99, 22, 2, 3, 99, 4, 5, 6, 99}));
    EXPECT_THROW((void)v.flat(), std::invalid_argument);
}

TEST(View, ScalarEmptyAndSingletonAxes) {
    int data[]{1, 2};
    View<int, 0> scalar(std::span{data}, {});
    EXPECT_EQ(scalar.size(), 1u);
    EXPECT_EQ(scalar.at({}), 1);
    EXPECT_THROW((View<int, 0>(std::span<int>{}, {})), std::length_error);
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    View<int, 3> empty(std::span<int>{}, {max, max, 0});
    EXPECT_TRUE(empty.flat().empty());
    EXPECT_THROW((void)empty.at({0, 0, 0}), std::out_of_range);
    constexpr auto min = std::numeric_limits<std::ptrdiff_t>::min();
    Matrix row(std::span{data}, {1, 2}, {min, 1});
    EXPECT_TRUE(row.contiguous());
    EXPECT_EQ(row.at({0, 1}), 2);
    EXPECT_TRUE(Matrix(std::span{data}, {0, 2}, {2, 1}, 2).flat().empty());
    EXPECT_THROW(Matrix(std::span{data}, {0, 2}, {2, 1}, 3), std::length_error);
}

TEST(View, RejectsOverrunOverflowAndWritableAlias) {
    std::array<int, 12> data{};
    constexpr auto min = std::numeric_limits<std::ptrdiff_t>::min();
    EXPECT_THROW(Matrix(std::span{data}, {4, 4}), std::length_error);
    EXPECT_THROW(Matrix(std::span{data}, {2, 2}, {-3, 1}, 2), std::length_error);
    EXPECT_THROW(Matrix(std::span{data}, {2, 2}, {10, 1}, 1), std::length_error);
    EXPECT_THROW(Matrix(std::span{data}, {3, 2}, {min, 1}), std::overflow_error);
    EXPECT_THROW(Matrix(std::span{data}, {2, 2}, {1, 1}), std::invalid_argument);
    EXPECT_THROW(Matrix(std::span{data}, {2, 2}, {0, 1}), std::invalid_argument);
    // Unique addresses alone do not prove separated stride envelopes.
    EXPECT_THROW(Matrix(std::span{data}, {3, 2}, {2, 3}), std::invalid_argument);
}

TEST(View, RejectsOversizedLogicalCountsEvenWithRepeatedAddresses) {
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    int one[1]{};
    EXPECT_THROW(Read(std::span{one}, {max, 2}, {0, 0}), std::overflow_error);
    EXPECT_THROW(Matrix(std::span{one}, {2, max}), std::overflow_error);
    Read broadcast(std::span{one}, {1, max}, {0, 0});
    EXPECT_EQ(broadcast.size(), max);
    EXPECT_EQ(&broadcast.at({0, max - 1}), one);
    EXPECT_EQ(broadcast.footprint().size(), 1u);
}

TEST(View, PermutedVolumeAgreesWithEnumeratedSourceIndices) {
    std::array<int, 24> data{};
    std::iota(data.begin(), data.end(), 0);
    View<int, 3> v(std::span{data}, {4, 2, 3}, {-1, 12, 4}, 3);
    std::size_t index = 0;
    for (std::size_t z = 0; z < 2; ++z) {
        for (std::size_t y = 0; y < 3; ++y) {
            for (std::size_t x = 0; x < 4; ++x) {
                EXPECT_EQ(&v.at({3 - x, z, y}), &data[index++]);
            }
        }
    }
}

TEST(View, EveryAcceptedSmallWritableLayoutHasDistinctAddresses) {
    std::array<int, 17> data{};
    for (int dy = -5; dy <= 5; ++dy) {
        for (int dx = -5; dx <= 5; ++dx) {
            // Derive the reachable addresses independently by enumerating the six cells.
            std::array offsets{0, dx, 2 * dx, dy, dy + dx, dy + 2 * dx};
            const std::set<int> unique(offsets.begin(), offsets.end());
            auto origin = static_cast<std::size_t>(-*unique.begin());
            Read r(std::span{data}, {2, 3}, {dy, dx}, origin);
            EXPECT_EQ(r.footprint().size(),
                      static_cast<std::size_t>(*unique.rbegin() - *unique.begin() + 1));
            for (std::size_t i = 0; i < offsets.size(); ++i) {
                EXPECT_EQ(&r.at({i / 3, i % 3}), data.data() + origin + offsets[i]);
            }
            try {
                Matrix w(std::span{data}, {2, 3}, {dy, dx}, origin);
                EXPECT_EQ(unique.size(), 6u);
                EXPECT_EQ(w.size(), 6u);
            } catch (const std::invalid_argument &) {
                // Compact, padded or permuted non-overlapping rows must work.
                EXPECT_FALSE((dx != 0 && std::abs(dy) > 2 * std::abs(dx)) ||
                             (dy != 0 && std::abs(dx) > std::abs(dy)));
            }
        }
    }
}

} // namespace
