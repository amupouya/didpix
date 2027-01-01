#include <didpix/tensor/copy.hpp>
#include <gtest/gtest.h>
#include <array>
#include <algorithm>

namespace {

using namespace didpix::tensor;

TEST(Copy, StridedReversalAndPadding) {
    std::array<std::uint16_t, 6> src{1, 2, 3, 4, 5, 6};
    std::array<std::uint16_t, 9> dst{9, 9, 9, 9, 9, 9, 9, 9, 9};
    View a(std::as_bytes(std::span{src}), DType::u16, Layout({3, 2}, {-1, 3}, 2));
    Writable b(std::as_writable_bytes(std::span{dst}), DType::u16, Layout({3, 2}, {3, -1}, 1));
    copy(a, b);
    EXPECT_EQ(dst, (std::array<std::uint16_t, 9>{6, 3, 9, 5, 2, 9, 4, 1, 9}));
    auto owner = pack(a, 12, Order::column);
    std::array<std::uint16_t, 6> expected{3, 2, 1, 6, 5, 4};
    auto ref = std::as_bytes(std::span{expected});
    EXPECT_TRUE(std::ranges::equal(owner.read().storage(), ref));
    EXPECT_THROW((void)pack(a, 11), std::length_error);
}

TEST(Copy, BroadcastIntoLargeVolumeAndPreserveBits) {
    std::array<std::uint64_t, 3> raw{0x8000000000000000ULL, 0x7ff800000000000eULL, 1};
    View a(std::as_bytes(std::span{raw}), DType::f64, Layout({8, 9, 32770}, {0, 0, 0}, 1));
    std::vector<std::uint64_t> output(a.layout().size());
    Writable b(std::as_writable_bytes(std::span{output}), DType::f64, Layout({8, 9, 32770}));
    copy(a, b);
    EXPECT_TRUE(std::ranges::all_of(output, [&](auto v) { return v == raw[1]; }));
}

TEST(Copy, RejectionBeforeWritingAndEmpty) {
    Tensor t(DType::i32, {4}, 16);
    EXPECT_THROW(copy(t.read(), t.write()), std::invalid_argument);
    Tensor other(DType::f32, {4}, 16);
    EXPECT_THROW(copy(t.read(), other.write()), std::invalid_argument);
    Tensor empty(DType::f32, {0}, 0);
    EXPECT_NO_THROW(copy(empty.read(), empty.write()));
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)pack(t.read(), 16, Order::row, stop.get_token()), std::runtime_error);
}

TEST(Copy, PitchedRowsRespectOriginsAndSignedStepsAcrossBlockBoundaries) {
    // Each row straddles the traversal limit. The source bottom row is
    // logically first. Bytes outside the destination rows must stay untouched.
    constexpr std::size_t width = 16385, rows = 4;
    constexpr std::ptrdiff_t from = width + 13, to = width + 9;
    std::vector<std::byte> src(rows * from, std::byte{254});
    std::vector<std::byte> dst(rows * to, std::byte{255});
    auto expected = dst;
    for (std::size_t y = 0; y < rows; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const auto v = std::byte((y * 17 + x) % 251);
            src[2 + y * from + x] = v;
            expected[3 + (rows - 1 - y) * to + x] = v;
        }
    }
    const View a(src, DType::u8, Layout({rows, width}, {-from, 1}, 2 + (rows - 1) * from));
    const Writable b(dst, DType::u8, Layout({rows, width}, {to, 1}, 3));
    copy(a, b);
    EXPECT_EQ(dst, expected);
}

TEST(Copy, CompactOffsetsAndCancellableCopyShareTheSameBounds) {
    constexpr std::size_t n = (1U << 21) + 7;
    std::vector<std::uint32_t> x(n + 4), y(n + 2, 42);
    for (std::size_t i = 0; i < x.size(); ++i) {
        x[i] = static_cast<std::uint32_t>(i);
    }
    const View a(std::as_bytes(std::span{x}), DType::u32, Layout({n}, {1}, 3));
    const Writable b(std::as_writable_bytes(std::span{y}), DType::u32, Layout({n}, {1}, 1));
    std::stop_source cancel;
    for (auto token : {std::stop_token{}, cancel.get_token()}) {
        std::ranges::fill(y, 42);
        copy(a, b, token);
        EXPECT_EQ(y.front(), 42u);
        EXPECT_EQ(y.back(), 42u);
        EXPECT_TRUE(std::equal(x.begin() + 3, x.end() - 1, y.begin() + 1));
    }
    cancel.request_stop();
    y[1] = 42;
    EXPECT_THROW(copy(a, b, cancel.get_token()), std::runtime_error);
    EXPECT_EQ(y[1], 42u);
    EXPECT_THROW(copy(b.read(), b), std::invalid_argument);
}

} // namespace
