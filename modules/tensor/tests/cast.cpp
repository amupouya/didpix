#include <didpix/tensor/cast.hpp>
#include <gtest/gtest.h>
#include <array>
#include <cmath>
#include <limits>

namespace {

using namespace didpix::tensor;

template <class S, class D>
void run(S &a, D &b, DType from, DType to, Overflow mode = Overflow::reject) {
    cast(View(std::as_bytes(std::span{a}), from, Layout({std::size(a)})),
         Writable(std::as_writable_bytes(std::span{b}), to, Layout({std::size(b)})), mode);
}

TEST(Cast, HalfPatternsAndRounding) {
    EXPECT_EQ(half(1.).bits, 0x3c00);
    EXPECT_EQ(half(65504).bits, 0x7bff);
    EXPECT_EQ(half(65520).bits, 0x7c00);
    EXPECT_EQ(half(0x1p-25).bits, 0);
    EXPECT_EQ(half(std::nextafter(0x1p-25, 1.)).bits, 1);
    EXPECT_EQ(half(1. + 0x1p-11).bits, 0x3c00);
    EXPECT_EQ(half(1. + 3 * 0x1p-11).bits, 0x3c02);
    EXPECT_EQ(bfloat(1.).bits, 0x3f80);
    EXPECT_EQ(bfloat(-0.).bits, 0x8000);
    EXPECT_EQ(bfloat(0x1p-133).bits, 1);
    EXPECT_TRUE(std::isnan(decode(F16{0x7e01})));
    EXPECT_TRUE(std::isinf(decode(BF16{0xff80})));
    for (unsigned i = 0; i < 65536; ++i) {
        const auto bits = static_cast<std::uint16_t>(i);
        const auto f = decode(F16{bits}), b = decode(BF16{bits});
        if (!std::isnan(f)) {
            ASSERT_EQ(half(f).bits, bits);
        }
        if (!std::isnan(b)) {
            ASSERT_EQ(bfloat(b).bits, bits);
        }
    }
}

TEST(Cast, WideIntegersStraddleBfloatMidpoints) {
    constexpr auto tie = (1ULL << 63) + (1ULL << 55);
    std::uint64_t x[]{tie - 1, tie, tie + 1};
    BF16 result[3]{};
    run(x, result, DType::u64, DType::bf16);
    EXPECT_EQ(result[0].bits, 0x5f00);
    EXPECT_EQ(result[1].bits, 0x5f00);
    EXPECT_EQ(result[2].bits, 0x5f01);
    std::int64_t y[]{-((1LL << 62) + (1LL << 54) + 1)};
    BF16 negative[1]{};
    run(y, negative, DType::i64, DType::bf16);
    EXPECT_EQ(negative[0].bits, 0xde81);
}

TEST(Cast, IntegerExtremesAvoidFloatingIntermediates) {
    std::uint64_t a[]{0, 0x7fffffffffffffffULL, 0x8000000000000000ULL, UINT64_MAX};
    std::int64_t b[4]{};
    EXPECT_THROW(run(a, b, DType::u64, DType::i64), std::range_error);
    run(a, b, DType::u64, DType::i64, Overflow::saturate);
    EXPECT_EQ(b[1], INT64_MAX);
    EXPECT_EQ(b[2], INT64_MAX);
    EXPECT_EQ(b[3], INT64_MAX);
    double d[]{-0x1p63, 0x1p63, 0x1p64, -.9};
    run(d, b, DType::f64, DType::i64, Overflow::saturate);
    EXPECT_EQ(b[0], INT64_MIN);
    EXPECT_EQ(b[1], INT64_MAX);
    EXPECT_EQ(b[3], 0);
    run(d, a, DType::f64, DType::u64, Overflow::saturate);
    EXPECT_EQ(a[0], 0u);
    EXPECT_EQ(a[1], 1ULL << 63);
    EXPECT_EQ(a[2], UINT64_MAX);
}

TEST(Cast, ExceptionalValuesAndBooleanStorage) {
    float a[]{-INFINITY, -1.7f, 0, 254.9f, INFINITY};
    std::uint8_t b[5]{};
    run(a, b, DType::f32, DType::u8, Overflow::saturate);
    EXPECT_EQ(b[0], 0);
    EXPECT_EQ(b[1], 0);
    EXPECT_EQ(b[3], 254);
    EXPECT_EQ(b[4], 255);
    run(a, b, DType::f32, DType::boolean);
    EXPECT_EQ(b[0], 1);
    EXPECT_EQ(b[2], 0);
    b[1] = 7;
    EXPECT_THROW(run(b, a, DType::boolean, DType::f32), std::invalid_argument);
    a[0] = NAN;
    EXPECT_THROW(run(a, b, DType::f32, DType::i8, Overflow::saturate), std::range_error);
}

TEST(Cast, StridedAndUnaligned) {
    std::int16_t a[]{1, 2, 3, 4};
    std::array<std::byte, 17> b{};
    cast(View(std::as_bytes(std::span{a}), DType::i16, Layout({2, 2}, {2, -1}, 1)),
         Writable(std::span{b}.subspan(1), DType::f32, Layout({2, 2}, Order::column)));
    EXPECT_EQ(load<float>(b.data() + 1), 2);
    EXPECT_EQ(load<float>(b.data() + 5), 4);
    EXPECT_EQ(load<float>(b.data() + 9), 1);
    EXPECT_EQ(load<float>(b.data() + 13), 3);
}

TEST(Cast, FloatToHalfRoundsEachNormalMidpointAndItsNeighbors) {
    std::vector<float> values;
    std::vector<std::uint16_t> expected;
    // The spacing in binade e is 2^(e-10). Every midpoint and its
    // adjacent binary32 neighbors are exactly representable.
    for (unsigned e = 1; e <= 30; ++e) {
        for (unsigned m = 0; m < 1024; ++m) {
            const auto code = e * 1024 + m;
            const float middle = std::ldexp(1024.5f + m, int(e) - 25);
            for (unsigned sign : {0u, 0x8000u}) {
                for (float x :
                     {std::nextafter(middle, 0.f), middle, std::nextafter(middle, INFINITY)}) {
                    values.push_back(sign ? -x : x);
                    expected.push_back(static_cast<std::uint16_t>(
                        sign | (code + (x > middle || (x == middle && (code & 1))))));
                }
            }
        }
    }
    std::vector<F16> actual(values.size());
    run(values, actual, DType::f32, DType::f16);
    for (std::size_t i = 0; i < values.size(); ++i) {
        ASSERT_EQ(actual[i].bits, expected[i]) << i;
    }
    float edge[]{0.f, -0.f, 0x1p-24f, 0x1p-25f, INFINITY, -INFINITY, NAN};
    F16 out[7];
    run(edge, out, DType::f32, DType::f16);
    const unsigned codes[]{0, 0x8000, 1, 0, 0x7c00, 0xfc00, 0x7e00};
    for (unsigned i = 0; i < 7; ++i) {
        EXPECT_EQ(out[i].bits, codes[i]);
    }
}

} // namespace
