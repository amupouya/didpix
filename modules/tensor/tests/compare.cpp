#include <didpix/tensor/compare.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace {

using namespace didpix::tensor;

template <class T>
View input(T &v, DType type) {
    return View(std::as_bytes(std::span{v}), type, Layout({std::size(v)}));
}

TEST(Compare, StableFiniteSummary) {
    double v[]{1.e12 + 1, 1.e12 + 2, 1.e12 + 3, NAN, INFINITY, -INFINITY};
    auto s = stats(input(v, DType::f64));
    EXPECT_EQ(s.finite, 3u);
    EXPECT_EQ(s.nan, 1u);
    EXPECT_EQ(s.positive_inf, 1u);
    EXPECT_EQ(s.negative_inf, 1u);
    EXPECT_EQ(s.minimum, 1.e12 + 1);
    EXPECT_EQ(s.maximum, 1.e12 + 3);
    EXPECT_EQ(s.mean, 1.e12 + 2);
    ASSERT_TRUE(s.stddev);
    EXPECT_NEAR(*s.stddev, std::sqrt(2. / 3), 1.e-14);
    auto empty = stats(View({}, DType::u64, Layout({0, 3})));
    EXPECT_FALSE(empty.mean);
    EXPECT_FALSE(empty.minimum);
}

TEST(Compare, RelativeToReferenceAndFirstLogicalIndex) {
    const float a[]{4, 2, 1, 7, 5, 4};
    const std::int16_t b[]{1, 2, 3, 4, 5, 6};
    View actual(std::as_bytes(std::span{a}), DType::f32, Layout({2, 3}, {3, -1}, 2));
    View ref(std::as_bytes(std::span{b}), DType::i16, Layout({2, 3}));
    const auto d = compare(actual, ref, {0, .2});
    EXPECT_EQ(d.mismatches, 1u);
    EXPECT_EQ(d.first, 2u);
    EXPECT_EQ(d.max_abs, 1);
    EXPECT_NEAR(d.mean_abs, 1. / 3, 1e-14);
    EXPECT_EQ(compare(actual, ref, {1, 0}).mismatches, 0u);
    EXPECT_THROW((void)compare(actual, ref, {0, NAN}), std::invalid_argument);
    EXPECT_THROW((void)compare(actual, input(b, DType::i16)), std::invalid_argument);
}

TEST(Compare, IntegerPrecisionAtStorageLimits) {
    std::uint64_t a[]{UINT64_MAX, 1ULL << 63, 7};
    std::uint64_t b[]{UINT64_MAX - 1, (1ULL << 63) + 1, 7};
    auto x = input(a, DType::u64);
    auto d = compare(x, input(b, DType::u64));
    EXPECT_EQ(d.mismatches, 2u);
    EXPECT_EQ(d.max_abs, 1);
    double c[]{0x1p64, 0x1p63, 7};
    auto y = input(c, DType::f64);
    EXPECT_EQ(compare(x, y).max_abs, 1);
    EXPECT_EQ(compare(y, x).mismatches, 1u);
    std::int64_t z[]{INT64_MIN, -1, -7};
    EXPECT_EQ(compare(input(z, DType::i64), x).mismatches, 3u);
}

TEST(Compare, ExceptionalValuesAndCancellation) {
    float a[]{NAN, INFINITY, -INFINITY, 0};
    float b[]{NAN, -INFINITY, -INFINITY, -0.f};
    auto x = input(a, DType::f32), y = input(b, DType::f32);
    EXPECT_EQ(compare(x, y).mismatches, 2u);
    auto d = compare(x, y, {0, 0, true});
    EXPECT_EQ(d.mismatches, 1u);
    EXPECT_EQ(d.first, 1u);
    EXPECT_EQ(d.finite_pairs, 1u);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)stats(x, stop.get_token()), std::runtime_error);
    EXPECT_THROW((void)compare(x, y, {}, stop.get_token()), std::runtime_error);
}

TEST(Compare, BytePrefixPreservesLogicalIndexAndAllDistances) {
    std::vector<std::uint8_t> a(49159, 17), b = a;
    auto compare_bytes = [&](Tolerance t = {}) {
        return compare(input(a, DType::u8), input(b, DType::u8), t);
    };
    EXPECT_EQ(compare_bytes().finite_pairs, a.size());
    b[16384 + 256] = 20;
    b.back() = 22;
    const auto d = compare_bytes({3, 0});
    EXPECT_EQ(d.first, b.size() - 1);
    EXPECT_EQ(d.mismatches, 1u);
    EXPECT_EQ(d.finite_pairs, a.size());
    EXPECT_EQ(d.max_abs, 5);
    EXPECT_NEAR(d.mean_abs, 8.L / a.size(), 1.e-15);
    EXPECT_EQ(compare_bytes().first, 16640u);
}

TEST(Compare, ByteMeanIncludesBothToleratedAndRejectedDifferences) {
    std::vector<std::uint8_t> a(81923, 3), b = a;
    b.front() = 4;
    b[49152 + 777] = 12;
    // Both differences contribute, including the first within tolerance.
    const auto d = compare(input(a, DType::u8), input(b, DType::u8), {1, 0});
    EXPECT_EQ(d.first, 49152u + 777);
    EXPECT_EQ(d.mismatches, 1u);
    EXPECT_EQ(d.finite_pairs, a.size());
    EXPECT_EQ(d.max_abs, 9);
    EXPECT_EQ(d.mean_abs, 10.L / a.size());
}

TEST(Compare, ByteMeansAreIndependentOfMismatchPosition) {
    std::vector<std::uint8_t> a(65539, 255), b = a;
    for (std::size_t i : {0u, 16384u, 32769u, 65538u}) {
        b[i] = 0;
        const auto d = compare(input(a, DType::u8), input(b, DType::u8));
        EXPECT_EQ(d.first, i);
        EXPECT_EQ(d.mismatches, 1u);
        EXPECT_EQ(d.mean_abs, 255.L / a.size());
        b[i] = 255;
    }
    std::fill(b.begin(), b.end(), 0);
    const auto dense = compare(input(a, DType::u8), input(b, DType::u8));
    EXPECT_EQ(dense.mismatches, a.size());
    EXPECT_EQ(dense.mean_abs, 255);
    EXPECT_EQ(dense.max_abs, 255);
}

TEST(Compare, SignedStepsRelativeToleranceAndBroadcast) {
    std::uint8_t a[]{6, 10, 12, 11}, b[]{10};
    View src(std::as_bytes(std::span{a}), DType::u8, Layout({4}, {-1}, 3));
    View ref(std::as_bytes(std::span{b}), DType::u8, Layout({4}, {0}));
    const auto d = compare(src, ref, {0, .125});
    EXPECT_EQ(d.mismatches, 2u);
    EXPECT_EQ(d.first, 1u);
    EXPECT_EQ(d.mean_abs, 1.75L);
    const auto s = stats(src);
    EXPECT_EQ(s.minimum, 6);
    EXPECT_EQ(s.maximum, 12);
    EXPECT_EQ(s.mean, 9.75L);
    EXPECT_NEAR(*s.stddev, std::sqrt(5.1875L), 1.e-14);
    EXPECT_EQ(stats(ref).stddev, 0);
}

TEST(Compare, NearlyConstantByteVarianceAndEmptyInputs) {
    std::vector<std::uint8_t> x(65539, 255);
    x.back() = 254;
    const auto n = static_cast<long double>(x.size());
    const auto s = stats(input(x, DType::u8));
    EXPECT_EQ(s.finite, x.size());
    EXPECT_NEAR(*s.mean, 255.L - 1 / n, 1.e-13);
    EXPECT_NEAR(*s.stddev, std::sqrt(n - 1) / n, 1.e-14);
    View empty({}, DType::u8, Layout({0}));
    EXPECT_FALSE(stats(empty).mean);
    EXPECT_EQ(compare(empty, empty).mean_abs, 0);
    EXPECT_THROW((void)compare(empty, input(x, DType::u8)), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)compare(empty, empty, {}, stop.get_token()), std::runtime_error);
}

} // namespace
