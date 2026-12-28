#include <didpix/img/hist.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::img {

struct Hist : testing::Test {
    unsigned char p[9]{10, 10, 10, 10, 200, 200, 200, 200, 200};
    View a{{std::as_bytes(std::span(p)), DType::u8, tensor::Layout({3, 3})}, Format::gray};
    tensor::Tensor output{DType::u8, {3, 3}, 9};
    Writable b{output.write(), Format::gray};
};

TEST_F(Hist, CountsAndStrictBoundary) {
    auto bins = histogram(a);
    EXPECT_EQ(bins[10], 4u);
    EXPECT_EQ(bins[200], 5u);
    EXPECT_EQ(threshold(a, b, Threshold::otsu), 10);
    EXPECT_EQ(std::ranges::count(b.bytes(), std::byte{255}), 5);
    threshold(a, b, Threshold::fixed, 200, true);
    EXPECT_EQ(std::ranges::count(b.bytes(), std::byte{255}), 9);
    EXPECT_THROW((void)histogram(a, 1), std::invalid_argument);
}

TEST_F(Hist, KnownCdfAndLocalMean) {
    equalize(a, b);
    EXPECT_EQ(b.row(0)[0], std::byte{0});
    EXPECT_EQ(b.row(2)[2], std::byte{255});
    adaptive(a, b, 3, 0, false);
    EXPECT_EQ(b.row(1)[1], std::byte{255});
    EXPECT_EQ(b.row(2)[2], std::byte{0});
    clahe(a, b, 256, 1, 1);
    EXPECT_EQ(b.row(0)[0], std::byte{113});
    EXPECT_EQ(b.row(2)[2], std::byte{255});
    EXPECT_THROW(clahe(a, b, 1, 0, 2), std::invalid_argument);
    EXPECT_THROW(adaptive(a, b, 1, 0), std::invalid_argument);
}

TEST_F(Hist, CountBeyondFloatPrecision) {
    tensor::Tensor large(DType::u8, {4097, 4097}, 17000000);
    auto h = histogram({large.read(), Format::gray});
    EXPECT_EQ(h[0], 16785409u);
}

} // namespace didpix::img
