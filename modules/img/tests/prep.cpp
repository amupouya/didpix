#include <cstring>
#include <algorithm>
#include <didpix/img/pack.hpp>
#include <cmath>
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

TEST(Prep, StreamedQuantizationUsesLogicalAxesAndReusedPixels) {
    std::array<uint8_t, 10> pixels{1, 2, 3, 4, 99, 5, 6, 7, 8, 99};
    const View frame({std::as_bytes(std::span(pixels)), DType::u8, tensor::Layout({2, 4}, {5, 1})},
                     Format::gray);
    const Channel order[]{{0, 2, -4}, {0, 2, 4}};
    const double scales[]{1, 2, 4, 8};
    const int64_t zeros[]{-3, 2, 0, 5};
    for (auto axes : {Axes::chw, Axes::hwc}) {
        const auto shape =
            axes == Axes::chw ? tensor::Shape{2, 2, 2, 4} : tensor::Shape{2, 2, 4, 2};
        std::array<int8_t, 32> bytes{};
        const tensor::Writable dest(std::as_writable_bytes(std::span(bytes)), DType::i8,
                                    tensor::Layout(shape));
        for (int axis = -4; axis < 0; ++axis) {
            const auto count = shape[axis + 4];
            size_t calls = 0;
            pack_batch(
                dest, Format::gray, axes, order,
                [&](size_t index) {
                    EXPECT_EQ(index, calls++);
                    pixels[0] = 1 + index;
                    return frame;
                },
                tensor::Quant{{scales, count}, {zeros, count}, axis});
            EXPECT_EQ(calls, 2u);
            for (size_t i = 0; i < bytes.size(); ++i) {
                const size_t n = i / 16, c = axes == Axes::chw ? i / 8 % 2 : i % 2;
                const size_t pos = axes == Axes::chw ? i % 8 : i / 2 % 8;
                const size_t chw[]{n, c, pos / 4, pos % 4}, hwc[]{n, pos / 4, pos % 4, c};
                const size_t k = (axes == Axes::chw ? chw : hwc)[axis + 4];
                const double sample = pos == 0 ? 1 + n : pos + 1;
                EXPECT_EQ(bytes[i],
                          std::nearbyint((2 * sample + (c ? 4 : -4)) / scales[k]) + zeros[k]);
            }
        }
    }
}

TEST(Prep, EncodedStorageAndPreflight) {
    const std::array<float, 2> pixels{1, -2};
    View frame({std::as_bytes(std::span(pixels)), DType::f32, tensor::Layout({1, 2})},
               Format::gray);
    const Channel order[]{{0}};
    size_t calls = 0;
    auto image = [&](size_t) {
        ++calls;
        return frame;
    };
    const double scale[]{1};
    const tensor::Quant params{scale};
    std::array<uint16_t, 2> bits{};
    auto dest = [&](DType type) {
        return tensor::Writable(std::as_writable_bytes(std::span(bits)), type,
                                tensor::Layout({1, 1, 2, 1}));
    };
    EXPECT_THROW(pack_batch(dest(DType::i16), Format::gray, Axes::hwc, order, image),
                 std::invalid_argument);
    EXPECT_THROW(pack_batch(dest(DType::bf16), Format::gray, Axes::hwc, order, image, params),
                 std::invalid_argument);
    EXPECT_THROW(pack_batch(dest(DType::u16), Format::gray, Axes::hwc, order, image,
                            tensor::Quant{scale, {}, 2}),
                 std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_ANY_THROW(pack_batch(dest(DType::i16), Format::gray, Axes::hwc, order, image, params,
                                stop.get_token()));
    EXPECT_EQ(calls, 0u);
    pack_batch(dest(DType::f16), Format::gray, Axes::hwc, order, image);
    EXPECT_EQ(bits, (std::array<uint16_t, 2>{0x3c00, 0xc000}));
    pack_batch(dest(DType::bf16), Format::gray, Axes::hwc, order, image);
    EXPECT_EQ(bits, (std::array<uint16_t, 2>{0x3f80, 0xc000}));
    pack_batch(dest(DType::u16), Format::gray, Axes::hwc, order, image, params);
    EXPECT_EQ(bits, (std::array<uint16_t, 2>{1, 0}));
    EXPECT_THROW(pack_batch(
                     dest(DType::u16), Format::gray, Axes::hwc, order,
                     [&](size_t) {
                         return View(dest(DType::u16).read().rebind(tensor::Layout({1, 2})),
                                     Format::gray);
                     },
                     params),
                 std::invalid_argument);
}

TEST(Prep, ByteTableMatchesEveryCodeAcrossRepeatedChannelsAndPadding) {
    std::array<uint8_t, 4 * 257> input{};
    for (size_t i = 0; i < 4; ++i) {
        for (size_t j = 0; j < 256; ++j) {
            input[i * 257 + j] = j;
        }
    }
    View image({std::as_bytes(std::span(input)), DType::u8, tensor::Layout({4, 256}, {257, 1})},
               Format::gray);
    const Channel order[]{{0, .5f, -60}, {0, -1, 127}};
    const double scales[]{1, .5};
    const int64_t zeros[]{-3, 5};
    std::array<int8_t, 2048> out{};
    const tensor::Writable dest(std::as_writable_bytes(std::span(out)), DType::i8,
                                tensor::Layout({1, 4, 256, 2}));
    pack_batch(
        dest, Format::gray, Axes::hwc, order, [&](size_t) { return image; },
        tensor::Quant{scales, zeros, -1});
    for (size_t i = 0; i < 1024; ++i) {
        const int x = i % 256;
        EXPECT_EQ(out[2 * i], std::nearbyint(x * .5 - 60) - 3);
        EXPECT_EQ(out[2 * i + 1], std::clamp(2 * (127 - x) + 5, -128, 127));
    }
}

TEST(Prep, PlanarBytesMatchScalarForPaddedRowsTailsAndReusedFrames) {
    constexpr size_t w = 413, h = 3, step = w * 3 + 5, plane = w * h;
    std::array<uint8_t, step * h> pixels{};
    for (size_t i = 0; i < pixels.size(); ++i) {
        pixels[i] = static_cast<uint8_t>(i * 37);
    }
    View frame(
        {std::as_bytes(std::span(pixels)), DType::u8, tensor::Layout({h, w, 3}, {step, 3, 1})},
        Format::bgr);
    std::vector<std::byte> storage(2 * 3 * plane * sizeof(float) + 2, std::byte{77});
    const tensor::Writable dst(std::span<std::byte>(storage).subspan(1, storage.size() - 2),
                               DType::f32, tensor::Layout({2, 3, h, w}));
    for (const auto indices : {std::array{2, 1, 0}, std::array{0, 1, 2}, std::array{0, 1, 0}}) {
        const Channel order[]{
            {indices[0], 1.f / 255, -1}, {indices[1], -0.5f, 12}, {indices[2], 1, 2}};
        auto check = [&] {
            for (size_t i = 0; i < 6 * plane; ++i) {
                auto channel = order[i / plane % 3];
                size_t j = i % plane;
                const auto value = pixels[j / w * step + j % w * 3 + channel.index];
                float actual;
                std::memcpy(&actual, storage.data() + 1 + sizeof(float) * i, sizeof(float));
                ASSERT_FLOAT_EQ(actual, value * channel.scale + channel.bias);
            }
            EXPECT_EQ(storage.front(), std::byte{77});
            EXPECT_EQ(storage.back(), std::byte{77});
        };
        prepare(std::array{frame, frame}, dst, Axes::chw, order);
        check();
        std::ranges::fill(storage, std::byte{77});
        size_t calls = 0;
        pack_batch(dst, Format::bgr, Axes::chw, order, [&](size_t i) {
            EXPECT_EQ(i, calls++);
            return frame;
        });
        EXPECT_EQ(calls, 2u);
        check();
        EXPECT_THROW(pack_batch(dst, Format::bgr, Axes::chw, order,
                                [&](size_t i) { return i ? frame.roi(0, 0, 1, 1) : frame; }),
                     std::invalid_argument);
    }
}

} // namespace didpix::img
