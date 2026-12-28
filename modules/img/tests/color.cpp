#include <didpix/img/color.hpp>
#include <gtest/gtest.h>

namespace didpix::img {

TEST(Color, PrimaryWeightsAndAlpha) {
    unsigned char p[]{255, 0, 0, 0, 255, 0, 0, 0, 255};
    View src({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({1, 3, 3})}, Format::rgb);
    tensor::Tensor mono(DType::u8, {1, 3}, 3), four(DType::u8, {1, 3, 4}, 12);
    Writable gray(mono.write(), Format::gray), bgra(four.write(), Format::bgra);
    color(src, gray);
    EXPECT_EQ(gray.row(0)[0], std::byte{76});
    EXPECT_EQ(gray.row(0)[1], std::byte{150});
    EXPECT_EQ(gray.row(0)[2], std::byte{29});
    color(src, bgra);
    EXPECT_EQ(bgra.row(0)[0], std::byte{0});
    EXPECT_EQ(bgra.row(0)[2], std::byte{255});
    EXPECT_EQ(bgra.row(0)[3], std::byte{255});
    color(bgra.read(), gray);
    EXPECT_EQ(gray.row(0)[0], std::byte{76});
}

TEST(Color, AllPairsAndKnownHue) {
    for (auto a : {Format::gray, Format::rgb, Format::rgba, Format::bgr, Format::bgra, Format::hsv,
                   Format::lab, Format::ycrcb}) {
        tensor::Tensor from(DType::u8, {2, 2, std::size_t(channels(a))}, 16);
        for (auto b : {Format::gray, Format::rgb, Format::rgba, Format::bgr, Format::bgra,
                       Format::hsv, Format::lab, Format::ycrcb}) {
            tensor::Tensor to(DType::u8, {2, 2, std::size_t(channels(b))}, 16);
            EXPECT_NO_THROW(color({from.read(), a}, {to.write(), b}));
        }
    }
    tensor::Tensor from(DType::u8, {1, 1, 3}, 3), to(DType::u8, {1, 1, 3}, 3);
    from.write().flat()[1] = std::byte{255};
    color({from.read(), Format::rgb}, {to.write(), Format::hsv});
    EXPECT_EQ(to.read().flat()[0], std::byte{60});
}

TEST(Color, RejectsUnsupportedDepth) {
    tensor::Tensor a(DType::u16, {1, 1, 3}, 6), b(DType::u16, {1, 1, 3}, 6);
    EXPECT_THROW(color({a.read(), Format::rgb}, {b.write(), Format::lab}), std::invalid_argument);
}

TEST(Color, DerivedSpaceAcrossPartialTiles) {
    tensor::Tensor a(DType::u8, {257, 513}, 257 * 513), b(DType::u8, {257, 513, 3}, 257 * 513 * 3);
    a.write().flat().back() = std::byte{155};
    color({a.read(), Format::gray}, {b.write(), Format::hsv});
    auto data = b.read().flat();
    EXPECT_EQ(data.back(), std::byte{155});
    EXPECT_EQ(data[data.size() - 2], std::byte{0});
    EXPECT_EQ(data[data.size() - 4], std::byte{0});
}

TEST(Color, HighDepthAndFloatAlpha) {
    std::uint16_t pixels[]{65535, 0, 0};
    std::uint16_t gray[1]{};
    color({{std::as_bytes(std::span(pixels)), DType::u16, tensor::Layout({1, 1, 3})}, Format::rgb},
          {{std::as_writable_bytes(std::span(gray)), DType::u16, tensor::Layout({1, 1})},
           Format::gray});
    EXPECT_NEAR(gray[0], .299 * 65535, 2);
    float mono[]{.25f}, result[4]{};
    color({{std::as_bytes(std::span(mono)), DType::f32, tensor::Layout({1, 1})}, Format::gray},
          {{std::as_writable_bytes(std::span(result)), DType::f32, tensor::Layout({1, 1, 4})},
           Format::rgba});
    EXPECT_FLOAT_EQ(result[0], .25f);
    EXPECT_FLOAT_EQ(result[3], 1.f);
}

} // namespace didpix::img
