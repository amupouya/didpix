#include <didpix/img/filter.hpp>
#include <gtest/gtest.h>

namespace didpix::img {

struct Filter : testing::Test {
    tensor::Tensor input{DType::u8, {5, 5}, 25}, out{DType::u8, {5, 5}, 25};
    View a{input.read(), Format::gray};
    Writable b{out.write(), Format::gray};
};

TEST_F(Filter, KnownImpulseResponse) {
    input.write().flat()[12] = std::byte{144};
    box(a, b, 3);
    EXPECT_EQ(b.row(2)[2], std::byte{16});
    gaussian(a, b, 3);
    EXPECT_EQ(b.row(2)[2], std::byte{36});
    EXPECT_EQ(b.row(1)[1], std::byte{9});
    median(a, b, 3);
    EXPECT_EQ(b.row(2)[2], std::byte{0});
    sharpen(a, b, 3);
    EXPECT_EQ(b.row(2)[2], std::byte{252});
    EXPECT_EQ(b.row(1)[1], std::byte{0});
}

TEST_F(Filter, AsymmetricKernelAndValidation) {
    input.write().flat()[12] = std::byte{80};
    filter(a, b, 3, std::array<float, 9>{0, 0, 0, 1, 0, 0, 0, 0, 0}, 2);
    EXPECT_EQ(b.row(2)[3], std::byte{82});
    EXPECT_EQ(b.row(2)[1], std::byte{2});
    EXPECT_THROW(filter(a, b, 3, {}), std::invalid_argument);
    EXPECT_THROW(box(a, b, 4), std::invalid_argument);
    EXPECT_THROW(gaussian(a, b, 3, -1), std::invalid_argument);
    EXPECT_THROW(median(a, b, 257), std::invalid_argument);
}

} // namespace didpix::img
