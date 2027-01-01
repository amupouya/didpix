#include <didpix/tensor/encode.hpp>
#include <didpix/tensor/quant.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <limits>

namespace {

using namespace didpix::tensor;

TEST(Quant, BoundEncoderChecksAxisStorageAndRounding) {
    Tensor dst(DType::i8, {2, 2}, 4);
    const double scale[]{.5, 2};
    const std::int64_t zero[]{3, -1};
    const Quant params{scale, zero, -1};
    const Quantizer<std::int8_t> code(dst.write(), params);
    EXPECT_EQ(code(.25, 0), 3);
    EXPECT_EQ(code(-.75, 0), 1);
    EXPECT_EQ(code(5, 1), 1);
    EXPECT_EQ(code(-7, 1), -5);
    EXPECT_EQ(code(INFINITY, 0), 127);
    EXPECT_EQ(code(-INFINITY, 1), -128);
    EXPECT_THROW((void)code(NAN), std::range_error);
    EXPECT_THROW((void)code(1, 2), std::out_of_range);
    EXPECT_THROW((void)Quantizer<std::uint8_t>(dst.write(), params), std::invalid_argument);
    EXPECT_THROW((void)Quantizer<std::int8_t>(dst.write(), {scale}), std::invalid_argument);
}

TEST(Quant, TiesBeforeOffsetAndSaturation) {
    float x[]{-INFINITY, -100, -1.25f, -.75f, -.25f, .25f, .75f, 1.25f, 100, INFINITY};
    std::array<std::int8_t, 10> y{};
    const double scale[]{.5};
    const std::int64_t zero[]{3};
    quantize(View(std::as_bytes(std::span{x}), DType::f32, Layout({10})),
             Writable(std::as_writable_bytes(std::span{y}), DType::i8, Layout({10})),
             {scale, zero});
    EXPECT_EQ(y, (std::array<std::int8_t, 10>{-128, -128, 1, 1, 3, 3, 5, 5, 127, 127}));
}

TEST(Quant, StridesAndAxisAreIndependent) {
    const double scales[]{.25, .5, 2};
    const std::int64_t zeros[]{1, 2, 3};
    std::int16_t codes[]{4, 8, -2, 6, 0, 1};
    std::array<float, 6> values{};
    View a(std::as_bytes(std::span{codes}), DType::i16, Layout({2, 3}, {1, 2}));
    Writable b(std::as_writable_bytes(std::span{values}), DType::f32, Layout({2, 3}, {3, -1}, 2));
    dequantize(a, b, {scales, zeros, -1});
    EXPECT_EQ(values, (std::array<float, 6>{-6, -2, .75f, -4, 2, 1.75f}));
}

TEST(Quant, MiddleAxisAcrossChunkBoundary) {
    const double scales[]{1, 2, 4};
    const float one[]{8};
    View a(std::as_bytes(std::span{one}), DType::f32, Layout({2, 3, 17001}, {0, 0, 0}));
    std::vector<std::uint8_t> v(a.layout().size());
    Writable b(std::as_writable_bytes(std::span{v}), DType::u8, Layout({2, 3, 17001}));
    quantize(a, b, {scales, {}, 1});
    for (std::size_t i = 0; i < v.size(); ++i) {
        ASSERT_EQ(v[i], 8u >> ((i / 17001) % 3));
    }
    std::vector<float> dense(v.size(), 8);
    quantize(View(std::as_bytes(std::span{dense}), DType::f32, Layout({2, 3, 17001})), b,
             {scales, {}, 1});
    for (std::size_t i = 0; i < v.size(); ++i) {
        ASSERT_EQ(v[i], 8u >> ((i / 17001) % 3));
    }
}

TEST(Quant, RejectInvalidMetadataBeforeWriting) {
    double x[]{0, 1};
    std::uint8_t out[]{42, 42};
    View a(std::as_bytes(std::span{x}), DType::f64, Layout({2}));
    Writable b(std::as_writable_bytes(std::span{out}), DType::u8, Layout({2}));
    double scale[]{1};
    std::int64_t bad[]{256};
    EXPECT_THROW(quantize(a, b, {scale, bad}), std::invalid_argument);
    EXPECT_THROW(quantize(a, b, {scale, {}, 0}), std::invalid_argument);
    EXPECT_THROW(quantize(a, b, {scale, {}, 1}), std::out_of_range);
    EXPECT_THROW(quantize(a, b, {}), std::invalid_argument);
    for (double s : {0., -1., double(NAN), double(INFINITY)}) {
        scale[0] = s;
        EXPECT_THROW(quantize(a, b, {scale}), std::invalid_argument);
    }
    EXPECT_EQ(out[0], 42);
    scale[0] = 1;
    Writable alias(std::as_writable_bytes(std::span{scale}), DType::u8, Layout({2}));
    EXPECT_THROW(quantize(a, alias, {scale}), std::invalid_argument);
    x[0] = NAN;
    EXPECT_THROW(quantize(a, b, {scale}), std::range_error);
    EXPECT_NO_THROW(quantize(View({}, DType::bf16, Layout({0})),
                             Writable({}, DType::u8, Layout({0})), {{}, {}, 0}));
}

TEST(Quant, SharedScaleRespectsReverseRowsAndPadding) {
    float x[]{1.25f, .75f, .25f, -1.25f, -.75f, -.25f};
    std::int8_t y[]{9, 9, 9, 9, 9, 9, 9, 9};
    const double scale[]{.5};
    const std::int64_t zero[]{1};
    quantize(View(std::as_bytes(std::span{x}), DType::f32, Layout({2, 3}, {3, -1}, 2)),
             Writable(std::as_writable_bytes(std::span{y}), DType::i8, Layout({2, 3}, {4, 1})),
             {scale, zero});
    const std::int8_t expected[]{1, 3, 3, 9, 1, -1, -1, 9};
    EXPECT_TRUE(std::ranges::equal(y, expected));
}

template <class Q>
void check_shared_bytes(DType type, std::int64_t zero) {
    constexpr std::size_t n = 32771;
    const double scale[]{.03125};
    const float values[]{-INFINITY, INFINITY, -.078125f, -.046875f, -.015625f, .015625f,
                         .046875f,  .078125f, 2.25f,     -2.25f,    0.f,       12.f};
    std::vector<float> x(n), restored(n);
    std::vector<Q> codes(n + 2, 17), expected(n + 2, 17);
    for (std::size_t i = 0; i < n; ++i) {
        x[i] = values[i % std::size(values)];
        const auto rounded = std::nearbyint(x[i] / scale[0]) + zero;
        expected[i + 1] =
            static_cast<Q>(std::clamp(rounded, double(std::numeric_limits<Q>::lowest()),
                                      double(std::numeric_limits<Q>::max())));
    }
    const View input(std::as_bytes(std::span{x}), DType::f32, Layout({n}));
    const Writable output(std::as_writable_bytes(std::span{codes}), type, Layout({n}, {1}, 1));
    const Writable decoded(std::as_writable_bytes(std::span{restored}), DType::f32, Layout({n}));
    const Quant params{scale, {&zero, 1}};
    quantize(input, output, params);
    ASSERT_EQ(codes, expected);
    dequantize(output.read(), decoded, params);
    for (std::size_t i = 0; i < n; ++i) {
        ASSERT_EQ(restored[i], float((expected[i + 1] - zero) * scale[0]));
    }
    x[16386] = NAN;
    EXPECT_THROW(quantize(input, output, params), std::range_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(dequantize(output.read(), decoded, params, stop.get_token()), std::runtime_error);
}

TEST(Quant, SharedBytesRoundBeforeOffsetAndRespectBlockTails) {
    check_shared_bytes<std::int8_t>(DType::i8, -11);
    check_shared_bytes<std::uint8_t>(DType::u8, 137);
}

template <class Q>
void check_reconstruction(DType type) {
    constexpr int low = std::numeric_limits<Q>::lowest();
    constexpr int high = std::numeric_limits<Q>::max();
    std::array<Q, 264> codes{};
    for (std::size_t i = 1; i < codes.size(); ++i) {
        codes[i] = static_cast<Q>(low + static_cast<int>((i - 1) % 256));
    }
    // Offset both views by one element. Check every byte and all eight tails
    // against the public binary64 formula, independently of the encoder.
    for (std::size_t n = 256; n < 264; ++n) {
        const View input(std::as_bytes(std::span{codes}), type, Layout({n}, {1}, 1));
        for (const std::int64_t zero : {low, 0, high}) {
            for (const double scale : {0.01, 1.0 + 0x1p-24, 0x1p-148}) {
                std::array<float, 265> values;
                values.fill(-999.f);
                const Writable output(std::as_writable_bytes(std::span{values}), DType::f32,
                                      Layout({n}, {1}, 1));
                dequantize(input, output, {{&scale, 1}, {&zero, 1}});
                EXPECT_EQ(values.front(), -999.f);
                EXPECT_EQ(values[n + 1], -999.f);
                for (std::size_t i = 1; i <= n; ++i) {
                    const auto expected = static_cast<float>((codes[i] - zero) * scale);
                    ASSERT_EQ(std::bit_cast<std::uint32_t>(values[i]),
                              std::bit_cast<std::uint32_t>(expected))
                        << i;
                }
            }
        }
    }
}

TEST(Quant, ReconstructAllSignedAndUnsignedCodesWithBinary64Scale) {
    check_reconstruction<std::int8_t>(DType::i8);
    check_reconstruction<std::uint8_t>(DType::u8);
}

TEST(Quant, ReconstructReversedBytesIntoPaddedOutput) {
    const std::uint8_t codes[]{0, 1, 2, 3, 4, 5, 6, 7, 255};
    const double scale[]{.5};
    const std::int64_t zero[]{5};
    std::array<float, 18> values;
    values.fill(-99.f);
    dequantize(View(std::as_bytes(std::span{codes}), DType::u8, Layout({9}, {-1}, 8)),
               Writable(std::as_writable_bytes(std::span{values}), DType::f32, Layout({9}, {2})),
               {scale, zero});
    for (std::size_t i = 0; i < 9; ++i) {
        EXPECT_EQ(values[i * 2], (codes[8 - i] - 5) * .5f);
        EXPECT_EQ(values[i * 2 + 1], -99.f);
    }
}

} // namespace
