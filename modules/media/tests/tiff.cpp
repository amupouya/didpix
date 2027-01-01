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
    size_t seen = 0;
    auto collect = [&](Rect r, img::View pixels) {
        EXPECT_EQ(pixels.rows(), int(r.height));
        EXPECT_EQ(pixels.cols(), int(r.width));
        EXPECT_EQ(pixels.dtype(), tensor::DType::u16);
        for (uint32_t y = 0; y < r.height; ++y) {
            auto expected = std::span(samples).subspan((r.y + y) * 33 + r.x, r.width);
            EXPECT_TRUE(std::ranges::equal(pixels.row(y), std::as_bytes(expected)));
            seen += r.width;
        }
    };
    EXPECT_THROW((void)t.visit(1, {15, 15, 18, 20}, 8, 512, collect), std::length_error);
    EXPECT_THROW((void)t.visit(1, {15, 15, 18, 20}, 9, 511, collect), std::length_error);
    EXPECT_THROW((void)t.visit(1, {32, 34, 2, 1}, 9, 512, collect), std::invalid_argument);
    EXPECT_EQ(seen, 0u);
    EXPECT_EQ(t.visit(1, {15, 15, 18, 20}, 9, 512, collect), 9u);
    EXPECT_EQ(seen, 360u);
    auto fail = [](Rect, img::View) { throw std::runtime_error("stop"); };
    EXPECT_THROW((void)t.visit(1, {0, 0, 32, 32}, 4, 512, fail), std::runtime_error);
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
    size_t count = 0;
    (void)t.visit(0, {1, 0, 1, 2}, 2, 64, [&](Rect r, img::View pixels) {
        for (int y = 0; y < pixels.rows(); ++y) {
            EXPECT_EQ(pixels.row(y)[0], std::byte(a[(r.y + y) * 2 + 1]));
            ++count;
        }
    });
    EXPECT_EQ(count, 2u);
    auto result = t.read(0, {1, 0, 1, 2}, 64);
    EXPECT_EQ(result.pixels.read().flat()[1], std::byte{4});
    EXPECT_THROW((void)encode_tiff({&v, 1}, 0, {.encoded = 10}), std::length_error);
}

} // namespace didpix::media
