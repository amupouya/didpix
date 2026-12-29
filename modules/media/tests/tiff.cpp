#include <didpix/media/tiff.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::media {

TEST(Tiff, WindowAcrossFourTilesAndTwoPages) {
    std::array<uint16_t, 33 * 35> samples{};
    for (size_t i = 0; i < samples.size(); ++i) {
        samples[i] = i;
    }
    img::View v({std::as_bytes(std::span(samples)), tensor::DType::u16, tensor::Layout({35, 33})},
                img::Format::gray);
    std::array pages{v, v};
    auto b = encode_tiff(pages, 16, {}, true);
    Tiff t{io::Reader(b)};
    ASSERT_EQ(t.pages(), 2u);
    EXPECT_TRUE(t.page(0).tiled);
    auto result = t.read(1, {15, 15, 2, 2}, 512);
    EXPECT_EQ(result.blocks, 4u);
    std::array<uint16_t, 4> expected{510, 511, 543, 544};
    EXPECT_TRUE(
        std::ranges::equal(result.pixels.read().flat(), std::as_bytes(std::span(expected))));
    EXPECT_EQ(t.read(0, {32, 34, 1, 1}, 512).blocks, 1u);
    EXPECT_THROW((void)t.read(0, {32, 34, 2, 1}, 512), std::out_of_range);
    EXPECT_THROW((void)t.read(0, {0, 0, 1, 1}, 511), std::length_error);
}

TEST(Tiff, StripAndWriteCeiling) {
    std::array<uint8_t, 4> a{1, 2, 3, 4};
    img::View v({std::as_bytes(std::span(a)), tensor::DType::u8, tensor::Layout({2, 2})},
                img::Format::gray);
    auto b = encode_tiff({&v, 1});
    Tiff t{io::Reader(b)};
    EXPECT_FALSE(t.page(0).tiled);
    auto result = t.read(0, {1, 0, 1, 2}, 64);
    EXPECT_EQ(result.pixels.read().flat()[1], std::byte{4});
    EXPECT_THROW((void)encode_tiff({&v, 1}, 0, {.encoded = 10}), std::length_error);
}

} // namespace didpix::media
