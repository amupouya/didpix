#include <didpix/img/view.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::img {

TEST(View, PaddedCropBorrowsExactBytes) {
    std::array<std::byte, 32> data{};
    Writable image({data, DType::u8, tensor::Layout({3, 3, 3}, {10, 3, 1}, 2)}, Format::rgb);
    auto crop = image.roi(1, 1, 2, 2);
    EXPECT_EQ(crop.step(), 10u);
    EXPECT_EQ(crop.bytes().size(), 16u);
    EXPECT_EQ(crop.read().row(0).data(), data.data() + 15);
    crop.row(1).back() = std::byte{23};
    EXPECT_EQ(data[30], std::byte{23});
    EXPECT_EQ(data[31], std::byte{});
    EXPECT_THROW((void)crop.roi(0, 0, 3, 1), std::out_of_range);
    EXPECT_THROW((void)crop.row(-1), std::out_of_range);
    EXPECT_THROW(check(image.read(), image), std::invalid_argument);
}

TEST(View, RejectsInvalidStorageAndFormats) {
    std::array<std::byte, 64> data{};
    auto make = [&](const tensor::Layout &layout, Format f = Format::gray, DType t = DType::u8) {
        return View({data, t, layout}, f);
    };
    EXPECT_THROW(make(tensor::Layout({2, 3}), Format::rgb), std::invalid_argument);
    EXPECT_THROW(make(tensor::Layout({2, 3, 3}, {9, 1, 3}), Format::rgb), std::invalid_argument);
    EXPECT_THROW(make(tensor::Layout({2, 3}, {-3, 1}, 3)), std::invalid_argument);
    EXPECT_THROW(make(tensor::Layout({2, 0})), std::invalid_argument);
    EXPECT_THROW(make(tensor::Layout({2, 2}), Format::gray, DType::i32), std::invalid_argument);
    EXPECT_THROW((void)channels(static_cast<Format>(77)), std::invalid_argument);
    alignas(float) std::byte unaligned[17]{};
    EXPECT_THROW(
        View({std::span(unaligned).subspan(1), DType::f32, tensor::Layout({2, 2})}, Format::gray),
        std::invalid_argument);
}

TEST(View, FrameAndShapeContract) {
    tensor::Tensor image(DType::u16, {720, 1280, 4}, 7372800);
    auto out = Writable(image.write(), Format::rgba);
    EXPECT_EQ(out.step(), 10240u);
    EXPECT_EQ(out.row(719).size(), 10240u);
    EXPECT_NO_THROW(check(out.roi(0, 0, 1280, 360).read(), out.roi(0, 360, 1280, 360)));
    EXPECT_THROW(check(out.roi(0, 0, 1, 1).read(), out.roi(0, 1, 2, 1)), std::invalid_argument);
}

} // namespace didpix::img
