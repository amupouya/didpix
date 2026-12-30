#include <didpix/apps/probe/diff.hpp>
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

} // namespace didpix::apps::probe
