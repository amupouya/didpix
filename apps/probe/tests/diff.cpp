#include <didpix/apps/probe/diff.hpp>
#include <didpix/tensor/cast.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Diff, ExtraScaleIsSupportedOnlyByVaryingSignals) {
    std::array<float, 3> a{0, .5f / 255, 1.f / 255}, b{0, .5f, 1};
    auto frame = [](auto &v) {
        return Capture{{std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout({3})},
                       Site::input};
    };
    auto d = diff(frame(a), frame(b));
    ASSERT_TRUE(d.values);
    EXPECT_EQ(d.values->mismatches, 2u);
    EXPECT_TRUE(d.extra_divide_255);
    a.fill(1.f / 255);
    b.fill(1);
    EXPECT_FALSE(diff(frame(a), frame(b)).extra_divide_255);
}

TEST(Diff, EqualPixelsInDifferentOrders) {
    std::array<uint8_t, 6> hwc{1, 2, 3, 4, 5, 6}, chw{1, 4, 2, 5, 3, 6};
    Capture a{{std::as_bytes(std::span(hwc)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
              Site::input};
    Capture b{{std::as_bytes(std::span(chw)), tensor::DType::u8, tensor::Layout({3, 1, 2})},
              Site::input};
    EXPECT_TRUE(diff(a, b).shape);
    EXPECT_EQ(aligned(a, Axes::hwc, 0, b, Axes::chw, 0).values->mismatches, 0u);
}

TEST(Diff, MixedNumericRepresentationsPreserveTheSameMismatch) {
    using enum tensor::DType;
    constexpr tensor::DType types[]{u8, i8, u16, i16, u32, i32, u64, i64, f16, bf16, f32, f64};
    auto pair = [](uint8_t last, tensor::DType type) {
        std::array<uint8_t, 2> bytes{0, last};
        tensor::Tensor values(type, {2}, 16);
        tensor::cast({std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({2})},
                     values.write());
        return values;
    };
    for (auto x : types) {
        const auto a = pair(1, x);
        for (auto y : types) {
            const auto b = pair(2, y);
            const auto d = diff({a.read(), Site::input}, {b.read(), Site::input});
            ASSERT_TRUE(d.values);
            EXPECT_EQ(d.values->mismatches, 1u);
            EXPECT_FALSE(d.extra_divide_255);
        }
    }
}
} // namespace didpix::apps::probe
