#include <didpix/img/warp.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace didpix::img {

struct Warp : testing::Test {
    unsigned char p[6]{1, 2, 3, 4, 5, 6};
    View a{{std::as_bytes(std::span(p)), DType::u8, tensor::Layout({2, 3})}, Format::gray};
    tensor::Tensor output{DType::u8, {5, 6}, 30};
    Writable b{output.write(), Format::gray};
};

TEST_F(Warp, AllOrientationsAndLabels) {
    const char *expected[]{"123456", "321654", "654321", "456123",
                           "142536", "415263", "635241", "362514"};
    for (int o = 1; o <= 8; ++o) {
        auto dest = b.roi(0, 0, o > 4 ? 2 : 3, o > 4 ? 3 : 2);
        auto map = orient(a, dest, o);
        for (int i = 0; i < 6; ++i) {
            EXPECT_EQ(dest.row(i / dest.cols())[i % dest.cols()],
                      std::byte(expected[o - 1][i] - '0'));
            auto q = geo::map_point(map, {i % 3 + .5, i / 3 + .5}).point;
            EXPECT_EQ(dest.row(int(q.y))[int(q.x)], std::byte(i + 1));
        }
    }
    EXPECT_THROW(orient(a, b, 9), std::invalid_argument);
}

TEST_F(Warp, PackedReflectionPreservesChannelsPaddingAndPixelCenters) {
    for (int width : {1, 2, 4, 5, 6, 9, 10, 11, 15, 16, 17, 31, 32, 33, 415, 416, 417}) {
        const size_t n = width, pitch = n * 3 + 7;
        const tensor::Layout layout({3, n, 3}, {std::ptrdiff_t(pitch), 3, 1}, 1);
        std::vector<std::byte> input(3 * pitch);
        for (size_t i = 0; i < input.size(); ++i) {
            input[i] = std::byte(i * 41);
        }
        const View source({input, DType::u8, layout}, Format::bgr);
        for (bool vertical : {false, true}) {
            std::vector<std::byte> output(input.size(), std::byte{0xa5});
            auto expected = output;
            const Writable dst({output, DType::u8, layout}, Format::bgr);
            const auto map = flip(source, dst, true, vertical);
            for (int y = 0; y < 3; ++y) {
                const int dy = vertical ? 2 - y : y;
                for (int x = 0; x < width; ++x) {
                    const auto q = geo::map_point(map, {x + .5, y + .5}).point;
                    ASSERT_EQ(q.x, width - x - .5);
                    ASSERT_EQ(q.y, dy + .5);
                    for (int c = 0; c < 3; ++c) {
                        expected[1 + dy * pitch + 3 * (width - x - 1) + c] =
                            input[1 + y * pitch + 3 * x + c];
                    }
                }
            }
            EXPECT_EQ(output, expected) << width;
            EXPECT_THROW(flip(dst.read(), dst, true, vertical), std::invalid_argument);
        }
    }
}

TEST_F(Warp, LetterboxOddAndPad) {
    auto fit = letterbox(a, b, {87}, Sample::nearest);
    EXPECT_EQ(fit.bottom, 1u);
    EXPECT_EQ(b.row(4)[2], std::byte{87});
    EXPECT_EQ(b.row(3)[5], std::byte{6});
    auto m = pad(a, b, 1, 2, Border::replicate);
    EXPECT_DOUBLE_EQ(geo::map_point(m, {0, 0}).point.y, 2);
    EXPECT_EQ(b.row(0)[0], std::byte{1});
    EXPECT_EQ(b.row(4)[5], std::byte{6});
    EXPECT_THROW(pad(a, b, -1, 2), std::invalid_argument);
}

TEST_F(Warp, PixelCentersAndPerspective) {
    auto dest = b.roi(0, 0, 3, 2);
    warp(a, dest, geo::rotate(std::numbers::pi, {1.5, 1}), Sample::nearest);
    EXPECT_EQ(dest.row(0)[0], std::byte{6});
    warp(a, b, geo::Map2({1, 0, 0, 0, 1, 0, .05, 0, 1}), Sample::nearest, Border::constant, {33});
    EXPECT_EQ(b.row(0)[1], std::byte{2});
    EXPECT_EQ(b.row(3)[4], std::byte{33});
    EXPECT_THROW(warp(a, b, geo::Map2({1, 0, 0, 0, 1, 0, .5, 0, 1})), std::invalid_argument);
    EXPECT_THROW(warp(a, b, {}, Sample::area), std::invalid_argument);
}

TEST_F(Warp, AverageAndCrop) {
    resize(a.roi(0, 0, 2, 2), b.roi(0, 0, 1, 1), Sample::area);
    EXPECT_EQ(b.row(0)[0], std::byte{3});
    EXPECT_THROW(resize(a, b, static_cast<Sample>(55)), std::invalid_argument);
}

TEST_F(Warp, RejectsOversizedFixedPointSamplingBeforeWrites) {
    tensor::Tensor wide(DType::u8, {1, 32768}, 32768);
    View source(wide.read(), Format::gray);
    b.row(0)[0] = std::byte{19};
    EXPECT_THROW(resize(source, b, Sample::nearest), std::length_error);
    EXPECT_THROW(letterbox(source, b, {57}, Sample::nearest), std::length_error);
    EXPECT_THROW(warp(source, b, {}), std::length_error);
    EXPECT_EQ(b.row(0)[0], std::byte{19});
}

} // namespace didpix::img
