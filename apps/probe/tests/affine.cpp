#include <didpix/apps/probe/affine.hpp>
#include <limits>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Affine, IdentifyReverseChannelsAndOutputPadding) {
    std::array<uint8_t, 12> pixels{0, 0, 0, 0, 1, 2, 4, 0, 5, 6, 3, 0};
    std::array<float, 12> values{-3, -2, -1, 5, 0, 8, 11, -1, 10, 1, 2, 11};
    img::View rgb({std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({1, 4, 3})},
                  img::Format::rgb);
    auto fits =
        fit(rgb, {std::as_bytes(std::span(values)), tensor::DType::f32, tensor::Layout({1, 4, 3})},
            {1, 0, 3, 1});
    ASSERT_EQ(fits.size(), 6u);
    EXPECT_EQ(fits[0].order, (std::array{2, 1, 0}));
    EXPECT_NEAR(fits[0].scale[0], 2, 1e-10);
    EXPECT_NEAR(fits[0].offset[2], 8, 1e-10);
    EXPECT_EQ(fits[0].padding.value(), (Triple{-3, -2, -1}));
    EXPECT_LT(fits[0].error, 1e-6);
}

TEST(Affine, FlatEvidenceIsInsufficient) {
    std::array<std::byte, 12> bytes{};
    tensor::View v(bytes, tensor::DType::u8, tensor::Layout({1, 4, 3}));
    img::View rgb(v, img::Format::rgb);
    EXPECT_TRUE(fit(rgb, v, {0, 0, 4, 1}).empty());
    EXPECT_THROW((void)fit(rgb, v, {1, 0, 4, 1}), std::invalid_argument);
}

TEST(Affine, NegativeStrideAndNonfiniteSample) {
    std::array<uint8_t, 12> pixels{0, 0, 0, 0, 1, 2, 4, 0, 5, 6, 3, 0};
    std::array<float, 12> values{6, 3, 0, 4, 0, 5, 0, 1, 2, 0, 0, 0};
    img::View rgb({std::as_bytes(std::span(pixels)), tensor::DType::u8, tensor::Layout({1, 4, 3})},
                  img::Format::rgb);
    tensor::View view(std::as_bytes(std::span(values)), tensor::DType::f32,
                      tensor::Layout({1, 4, 3}, {12, -3, 1}, 9));
    auto result = fit(rgb, view, {0, 0, 4, 1});
    ASSERT_FALSE(result.empty());
    EXPECT_EQ(result.front().order, (std::array{0, 1, 2}));
    EXPECT_LT(result.front().error, 1e-6);
    values.back() = std::numeric_limits<float>::quiet_NaN();
    EXPECT_TRUE(fit(rgb, view, {0, 0, 4, 1}).empty());
}
} // namespace didpix::apps::probe
