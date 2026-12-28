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

} // namespace
