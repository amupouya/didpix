#include <didpix/img/prep.hpp>
#include <gtest/gtest.h>

namespace didpix::img {

TEST(Prep, FusedBatchAndChannelOrder) {
    std::array<unsigned char, 14> p{1, 2, 3, 4, 5, 6, 99, 7, 8, 9, 10, 11, 12, 99};
    View image({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({2, 2, 3}, {7, 3, 1})},
               Format::bgr);
    std::array images{image.roi(0, 0, 2, 1), image.roi(0, 1, 2, 1)};
    std::array channels{Channel{2, 0.5f, -1}, Channel{0}};
    std::array<float, 8> result{};
    tensor::Writable dest(std::as_writable_bytes(std::span(result)), DType::f32,
                          tensor::Layout({2, 2, 1, 2}));
    prepare(images, dest, Axes::chw, channels);
    EXPECT_EQ(result, (std::array<float, 8>{.5f, 2, 1, 4, 3.5f, 5, 7, 10}));
    auto nhwc = dest.rebind(tensor::Layout({2, 1, 2, 2}));
    prepare(images, nhwc, Axes::hwc, channels);
    EXPECT_EQ(result, (std::array<float, 8>{.5f, 1, 2, 4, 3.5f, 7, 5, 10}));
    EXPECT_THROW(prepare(images, nhwc, Axes::chw, channels), std::invalid_argument);
    std::stop_source cancel;
    cancel.request_stop();
    EXPECT_THROW(prepare(images, dest, Axes::chw, channels, cancel.get_token()),
                 std::runtime_error);
    channels[0].index = 3;
    EXPECT_THROW(prepare(images, dest, Axes::chw, channels), std::invalid_argument);
}

TEST(Prep, CalibrationHasKnownSpatialSignals) {
    tensor::Tensor src(DType::u8, {8, 16, 3}, 384);
    Writable out(src.write(), Format::rgb);
    calibration(out);
    EXPECT_EQ(out.row(7).back(), std::byte{224});
    EXPECT_EQ(out.row(4)[6], std::byte{34});
    EXPECT_EQ(out.row(4)[7], std::byte{145});
    EXPECT_EQ(out.row(4)[8], std::byte{255});
    EXPECT_THROW(calibration(out.roi(0, 0, 7, 8)), std::invalid_argument);
}

TEST(Prep, RawSixteenBitAndFloat) {
    std::array<unsigned short, 2> p{512, 1024};
    View a({std::as_bytes(std::span(p)), DType::u16, tensor::Layout({1, 2})}, Format::gray);
    std::array<float, 2> r{};
    tensor::Writable dest(std::as_writable_bytes(std::span(r)), DType::f32,
                          tensor::Layout({1, 2, 1}));
    std::array order{Channel{0, 1.f / 512}};
    prepare(std::array{a}, dest, Axes::hwc, order);
    EXPECT_EQ(r[1], 2);
    View f(dest.read(), Format::gray);
    EXPECT_THROW(prepare(std::array{f}, dest, Axes::hwc, order), std::invalid_argument);
}

} // namespace didpix::img
