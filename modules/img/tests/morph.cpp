#include <didpix/img/morph.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::img {

TEST(Morph, PointAndHole) {
    tensor::Tensor input(DType::u8, {7, 7}, 49), out(DType::u8, {7, 7}, 49);
    Writable a(input.write(), Format::gray), b(out.write(), Format::gray);
    a.row(3)[3] = std::byte{1};
    auto count = [&]() { return std::ranges::count(b.bytes(), std::byte{1}); };
    morph(a.read(), b, Morph::dilate, 3, 3, Element::cross);
    EXPECT_EQ(count(), 5);
    morph(a.read(), b, Morph::dilate, 3, 3, Element::rect, 2);
    EXPECT_EQ(count(), 25);
    morph(a.read(), b, Morph::open, 3, 3);
    EXPECT_EQ(count(), 0);
    morph(a.read(), b, Morph::top_hat, 3, 3);
    EXPECT_EQ(count(), 1);
    morph(a.read(), b, Morph::gradient, 3, 3);
    EXPECT_EQ(count(), 9);
    std::ranges::fill(a.bytes(), std::byte{1});
    a.row(3)[3] = std::byte{};
    morph(a.read(), b, Morph::close, 3, 3);
    EXPECT_EQ(count(), 49);
    morph(a.read(), b, Morph::black_hat, 3, 3);
    EXPECT_EQ(count(), 1);
    morph(a.read(), b, Morph::erode, 3, 3, Element::ellipse);
    EXPECT_EQ(count(), 44);
}

TEST(Morph, InvalidElements) {
    tensor::Tensor a(DType::u8, {1, 2}, 2), b(DType::u8, {1, 2}, 2);
    View src(a.read(), Format::gray);
    Writable dst(b.write(), Format::gray);
    EXPECT_THROW(morph(src, dst, Morph::open, 2, 3), std::invalid_argument);
    EXPECT_THROW(morph(src, dst, Morph::open, 3, 3, Element::rect, 0), std::invalid_argument);
}

} // namespace didpix::img
