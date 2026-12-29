#include <didpix/pipe/image.hpp>
#include <gtest/gtest.h>

namespace didpix::pipe {

TEST(Preprocess, ChannelRampAndNonSquarePacking) {
    std::array<unsigned char, 6> pixels{1, 2, 3, 4, 5, 6};
    img::View image{
        {std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
        img::Format::rgb};
    std::array<float, 6> values{};
    tensor::Writable output{std::as_writable_bytes(std::span(values)), tensor::DType::f32,
                            tensor::Layout({3, 1, 2})};
    pack(std::array{image}, output, {img::Axes::chw, {{2, 2, -1}, {1}, {0}}});
    EXPECT_EQ(values, (std::array<float, 6>{5, 11, 2, 5, 1, 4}));
    tensor::Tensor result(tensor::DType::u8, {1, 2, 3}, 6);
    img::Writable dest(result.write(), img::Format::bgr);
    (void)effect(image, dest, Color{});
    EXPECT_EQ(dest.row(0)[0], std::byte{3});
    EXPECT_EQ(dest.row(0)[5], std::byte{4});
    (void)effect(image, {result.write(), img::Format::rgb}, Saturation{1});
    EXPECT_EQ(dest.row(0)[2], std::byte{3});
}

TEST(Preprocess, PerAxisQuantizationAndNumericCast) {
    std::array<float, 4> values{1, 2, 3, 4};
    std::array<unsigned char, 4> codes{};
    tensor::Writable floats{std::as_writable_bytes(std::span(values)), tensor::DType::f32,
                            tensor::Layout({2, 2})};
    tensor::Writable bytes{std::as_writable_bytes(std::span(codes)), tensor::DType::u8,
                           tensor::Layout({2, 2})};
    Quantization quant{{.5, 2}, {1, 10}, 1};
    EXPECT_EQ(convert(floats.read(), bytes, quant), tensor::DType::u8);
    EXPECT_EQ(codes, (std::array<unsigned char, 4>{3, 11, 7, 12}));
    quant.decode = true;
    (void)convert(bytes.read(), floats, quant);
    EXPECT_EQ(values, (std::array<float, 4>{1, 2, 3, 4}));
    (void)convert(floats.read(), bytes, Cast{});
    EXPECT_EQ(codes, (std::array<unsigned char, 4>{1, 2, 3, 4}));
}

} // namespace didpix::pipe
