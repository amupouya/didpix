#include <didpix/img/blend.hpp>
#include <gtest/gtest.h>

namespace didpix::img {

TEST(Blend, OverAndDifference) {
    unsigned char p[]{255, 20, 40, 128, 255, 255, 255, 0};
    View fg({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({1, 2, 4})}, Format::rgba);
    tensor::Tensor a(DType::u8, {1, 2, 3}, 6), b(DType::u8, {1, 2, 3}, 6),
        c(DType::u8, {1, 2, 3}, 6);
    View bg(a.read(), Format::rgb);
    Writable dst(b.write(), Format::rgb), temp(c.write(), Format::rgb);
    over(bg, fg, dst);
    EXPECT_EQ(dst.bytes()[0], std::byte{128});
    EXPECT_EQ(dst.bytes()[1], std::byte{10});
    EXPECT_EQ(dst.bytes()[3], std::byte{0});
    blend(bg, dst.read(), temp, .25);
    EXPECT_EQ(temp.bytes()[0], std::byte{32});
    difference(temp.read(), bg, dst);
    EXPECT_EQ(dst.bytes()[0], std::byte{32});
    EXPECT_THROW(blend(bg, dst.read(), temp, 2), std::invalid_argument);
}

TEST(Blend, SparseAndDensePreserveGaps) {
    unsigned char p[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    View a({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({3, 4})}, Format::gray);
    tensor::Tensor output(DType::u8, {3, 4}, 12);
    Writable dest(output.write(), Format::gray);
    mask::Runs runs({4, 3}, {{0, 0, 0, 1}, {0, 0, 2, 3}, {0, 2, 3, 4}});
    unsigned char bits[]{1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1};
    auto dense = mask::dense(bits, {4, 3});
    auto verify = [&](const auto &m) {
        paint(a, dest, m, {{100}, 255});
        for (int i = 0; i < 12; ++i) {
            EXPECT_EQ(dest.bytes()[i], std::byte(bits[i] ? 100 : p[i]));
        }
    };
    verify(runs);
    verify(dense);
    paint(a, dest, runs, {{200}, 128});
    EXPECT_EQ(dest.bytes()[0], std::byte{101});
    bits[1] = 2;
    EXPECT_THROW(paint(a, dest, dense, {{0}}), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(paint(a, dest, runs, {{0}}, stop.get_token()), std::runtime_error);
}

TEST(Blend, PaddedColorAndSignedMaskStrides) {
    constexpr size_t width = 37, height = 5, pitch = width + 4;
    std::array<uint8_t, pitch * height> bits{};
    for (size_t i = 0; i < bits.size(); ++i) {
        bits[i] = (i % 5 < 2);
    }
    for (auto format : {Format::gray, Format::rgb, Format::bgr}) {
        const size_t n = channels(format);
        tensor::Tensor input(DType::u8, {height, pitch, n}, height * pitch * n);
        tensor::Tensor output(DType::u8, {height, pitch, n}, height * pitch * n);
        auto bytes = input.write().flat();
        for (size_t i = 0; i < bytes.size(); ++i) {
            bytes[i] = std::byte(i % 256);
        }
        const auto src = View(input.read(), format).roi(2, 0, width, height);
        auto dst = Writable(output.write(), format).roi(1, 0, width, height);
        for (int step : {-1, 0, 1}) {
            const size_t origin = step < 0 ? width : 1;
            mask::Dense grid(std::span{bits}, {1, height, width}, {0, pitch, step}, origin);
            const auto runs = mask::encode(grid, bits.size());
            for (int alpha : {0, 1, 127, 128, 254, 255}) {
                const Paint ink{{230, 50, 13}, static_cast<uint8_t>(alpha)};
                auto verify = [&](const auto &area) {
                    paint(src, dst, area, ink);
                    for (size_t y = 0; y < height; ++y) {
                        for (size_t x = 0; x < width; ++x) {
                            const auto selected =
                                bits[y * pitch + origin + static_cast<int>(x) * step];
                            for (size_t c = 0; c < n; ++c) {
                                const auto v = int(src.row(y)[x * n + c]);
                                const int expected =
                                    selected
                                        ? (v * (255 - alpha) + ink.color[c] * alpha + 127) / 255
                                        : v;
                                ASSERT_EQ(int(dst.row(y)[x * n + c]), expected);
                            }
                        }
                        EXPECT_EQ(output.read().flat()[y * pitch * n], std::byte{0});
                    }
                };
                verify(grid);
                verify(runs);
            }
        }
    }
}

TEST(Blend, BinaryValidationAcrossBlocksAndCancellation) {
    constexpr size_t n = 65539;
    tensor::Tensor input(DType::u8, {1, n}, n), output(DType::u8, {1, n}, n);
    const View src(input.read(), Format::gray);
    Writable dst(output.write(), Format::gray);
    std::vector<uint8_t> bits(n, 1);
    const auto grid = mask::dense(bits, {n, 1});
    bits.back() = 255;
    EXPECT_THROW(paint(src, dst, grid, {{10}, 0}), std::invalid_argument);
    bits.back() = 1;
    paint(src, dst, grid, {{37}});
    EXPECT_EQ(dst.bytes().back(), std::byte{37});
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(paint(src, dst, grid, {{0}}, stop.get_token()), std::runtime_error);
    EXPECT_EQ(dst.bytes()[0], std::byte{37});
}

} // namespace didpix::img
