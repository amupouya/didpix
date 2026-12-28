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

} // namespace didpix::img
