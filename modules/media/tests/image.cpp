#include <didpix/media/image.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::media {

TEST(Image, KnownPngAndHeader) {
    constexpr unsigned char samples[] = {
        137, 80,  78,  71, 13, 10,  26,  10, 0,   0,   0,   13,  73,  72, 68,  82, 0, 0,
        0,   1,   0,   0,  0,  1,   8,   2,  0,   0,   0,   144, 119, 83, 222, 0,  0, 0,
        12,  73,  68,  65, 84, 120, 156, 99, 248, 207, 192, 0,   0,   3,  1,   1,  0, 201,
        254, 146, 239, 0,  0,  0,   0,   73, 69,  78,  68,  174, 66,  96, 130};
    io::Reader src(std::as_bytes(std::span(samples)));
    EXPECT_EQ(inspect_image(src).size(), 3u);
    auto result = decode_image(src);
    EXPECT_EQ(result.view().bytes()[0], std::byte{255});
    EXPECT_EQ(result.view().bytes()[1], std::byte{0});
    EXPECT_THROW((void)decode_image(src, {.decoded = 2}), std::length_error);
    EXPECT_THROW((void)decode_image(src.window({0, 42})), Corrupt);
}

TEST(Image, NativeGray16AndLimits) {
    std::array<uint16_t, 3> a{1, 1000, 65535};
    img::View v({std::as_bytes(std::span(a)), tensor::DType::u16, tensor::Layout({1, 3})},
                img::Format::gray);
    auto b = encode_image(v);
    auto out = decode_image(io::Reader(b));
    EXPECT_EQ(out.info.type, tensor::DType::u16);
    EXPECT_TRUE(std::ranges::equal(out.view().bytes(), v.bytes()));
    EXPECT_THROW((void)encode_image(v, {}, {.encoded = 8}), std::length_error);
}

TEST(Image, ColorProfilesAndPaddedRows) {
    std::array<uint8_t, 16> a{255, 0, 0, 255, 0, 0, 12, 13, 255, 0, 0, 255, 0, 0, 14, 15};
    img::View v(
        {std::as_bytes(std::span(a)), tensor::DType::u8, tensor::Layout({2, 2, 3}, {8, 3, 1})},
        img::Format::rgb);
    for (auto f : {Format::jpeg, Format::webp, Format::png}) {
        auto b = encode_image(v, {f, 100, f != Format::jpeg});
        EXPECT_EQ(probe(io::Reader(b)), f);
        auto out = decode_image(io::Reader(b));
        for (int y = 0; y < 2; ++y) {
            EXPECT_GE(std::to_integer<int>(out.view().row(y)[0]), 250);
            EXPECT_LE(std::to_integer<int>(out.view().row(y)[2]), 4);
        }
    }
}

TEST(Image, LosslessWebpKeepsTransparentEvidence) {
    std::array<uint8_t, 8> rgba{17, 98, 63, 0, 66, 33, 1, 255};
    img::View src({std::as_bytes(std::span(rgba)), tensor::DType::u8, tensor::Layout({1, 2, 4})},
                  img::Format::rgba);
    auto b = encode_image(src, {Format::webp});
    auto out = decode_image(io::Reader(b));
    EXPECT_TRUE(std::ranges::equal(out.view().bytes(), src.bytes()));
    EXPECT_THROW((void)encode_image(src, {Format::webp}, {.encoded = 10}), std::length_error);
}

} // namespace didpix::media
