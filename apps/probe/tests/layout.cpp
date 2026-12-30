#include <didpix/apps/probe/layout.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Layout, TwoCompatibleOrdersStayAmbiguous) {
    std::array<std::byte, 45> data{};
    Capture input{{data, tensor::DType::u8, tensor::Layout({3, 5, 3})}, Site::input};
    ASSERT_EQ(layouts(input).size(), 2u);
    EXPECT_THROW((void)image(input, Axes::nchw), std::invalid_argument);
    EXPECT_THROW((void)image(input, Axes::hwc, 1), std::out_of_range);
}

TEST(Layout, SelectSecondNchwSampleWithoutPacking) {
    std::array<std::byte, 60> data{};
    data[50] = std::byte{91};
    Capture input{{data, tensor::DType::u8, tensor::Layout({2, 3, 2, 5})}, Site::input};
    auto v = image(input, Axes::nchw, 1);
    EXPECT_EQ(v.layout().shape(), (tensor::Shape{2, 5, 3}));
    EXPECT_EQ(v.at(std::array<size_t, 3>{0, 0, 2})[0], std::byte{91});
    EXPECT_EQ(v.storage().data(), data.data());
}

} // namespace didpix::apps::probe
