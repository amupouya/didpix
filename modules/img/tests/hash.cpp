#include <didpix/img/hash.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>

namespace didpix::img {

TEST(Hash, KnownBitOrder) {
    std::array<std::byte, 72> data{};
    View a({data, DType::u8, tensor::Layout({8, 9})}, Format::gray);
    data[0] = std::byte{10};
    data[70] = std::byte{10};
    EXPECT_EQ(ahash(a.roi(0, 0, 8, 8)), (Hash{1} << 63) | 1);
    EXPECT_EQ(dhash(a), (Hash{1} << 63) | 1);
    EXPECT_EQ(hamming(0, ~Hash{}), 64);
    EXPECT_EQ(hamming(0b110, 0b011), 2);
}

TEST(Hash, ConstantAndHorizontalFrequency) {
    tensor::Tensor image(DType::u8, {32, 32}, 1024);
    Writable a(image.write(), Format::gray);
    std::ranges::fill(a.bytes(), std::byte{100});
    EXPECT_EQ(phash(a.read()), 0u);
    EXPECT_EQ(ahash(a.read()), 0u);
    EXPECT_EQ(dhash(a.read()), 0u);
    for (int y = 0; y < 32; ++y) {
        std::ranges::fill(a.row(y).first(16), std::byte{200});
    }
    // A descending step has positive first and fifth horizontal cosine
    // coefficients, negative third and seventh, and no vertical frequency.
    EXPECT_EQ(phash(a.read()), 0b100010u);
    EXPECT_EQ(ahash(a.read()), 0x0f0f0f0f0f0f0f0fULL);
}

TEST(Hash, ExplicitGrayOnly) {
    tensor::Tensor rgb(DType::u8, {2, 2, 3}, 12);
    EXPECT_THROW((void)phash({rgb.read(), Format::rgb}), std::invalid_argument);
}

} // namespace didpix::img
