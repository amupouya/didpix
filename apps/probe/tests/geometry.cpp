#include <didpix/apps/probe/geometry.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Geometry, OddPaddingAndCentralCropUseActualRoundedExtents) {
    auto pad = geometry({8, 4}, {9, 9}, Mode::letterbox);
    EXPECT_EQ(pad.resized.height, 5u);
    EXPECT_EQ(pad.y, 2);
    auto crop = geometry({8, 4}, {5, 4}, Mode::center);
    EXPECT_EQ(crop.x, -1);
    EXPECT_DOUBLE_EQ(geo::map_point(crop.map, {3, 2}).point.x, 2.);
    EXPECT_THROW((void)geometry({0, 8}, {9, 9}, Mode::center), std::invalid_argument);
}

TEST(Geometry, RenderActualCropAndLimitWorkspace) {
    std::array<std::byte, 24> data{};
    data[3] = std::byte{91};
    img::View src({data, tensor::DType::u8, tensor::Layout({2, 4, 3})}, img::Format::rgb);
    auto clipped = render(src, {2, 2}, Mode::center);
    EXPECT_EQ(clipped.read().flat()[0], std::byte{91});
    EXPECT_THROW((void)render(src, {2, 2}, Mode::center, img::Sample::linear, 35),
                 std::length_error);
}

} // namespace didpix::apps::probe
