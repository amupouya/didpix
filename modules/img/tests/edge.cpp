#include <didpix/img/edge.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::img {

TEST(Edge, SignedRampAndImpulse) {
    unsigned char p[9]{9, 8, 7, 9, 8, 7, 9, 8, 7};
    float result[9]{};
    View a({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({3, 3})}, Format::gray);
    Writable b({std::as_writable_bytes(std::span(result)), DType::f32, tensor::Layout({3, 3})},
               Format::gray);
    derivative(a, b, Derivative::sobel_x);
    EXPECT_EQ(result[4], -8);
    derivative(a, b, Derivative::scharr_x);
    EXPECT_EQ(result[4], -32);
    derivative(a, b, Derivative::sobel_y);
    EXPECT_EQ(result[4], 0);
    p[4] = 18;
    derivative(a, b, Derivative::laplacian);
    EXPECT_EQ(result[4], -40);
    EXPECT_THROW(canny(a, b, 10, 20), std::invalid_argument);
}

TEST(Edge, VerticalStep) {
    tensor::Tensor input(DType::u8, {32, 32}, 1024), output(DType::u8, {32, 32}, 1024);
    Writable a(input.write(), Format::gray), b(output.write(), Format::gray);
    for (int y = 0; y < 32; ++y) {
        std::ranges::fill(a.row(y).subspan(16), std::byte{255});
    }
    canny(a.read(), b, 10, 30);
    for (int y = 0; y < 32; ++y) {
        EXPECT_EQ(std::ranges::count(b.row(y), std::byte{255}), 1);
        EXPECT_EQ(b.row(y)[15], std::byte{255});
    }
    EXPECT_THROW(canny(a.read(), b, 50, 5), std::invalid_argument);
    EXPECT_THROW(canny(a.read(), b, 10, 20, 4), std::invalid_argument);
}

} // namespace didpix::img
