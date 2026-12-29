#include <didpix/apps/cleaner/quality.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

TEST(Quality, InclusiveCutoffsAndStrictFractions) {
    unsigned char p[]{0, 5, 250, 255};
    img::View gray({std::as_bytes(std::span(p)), img::DType::u8, tensor::Layout({2, 2})},
                   img::Format::gray);
    const auto result = quality(gray, {.max_bright = .49});
    EXPECT_EQ(result.exposure.mean, 127.5);
    EXPECT_FALSE(result.underexposed);
    EXPECT_TRUE(result.overexposed);
    EXPECT_FALSE(result.blurry);
}

TEST(Quality, FlatFieldAndInvalidPolicy) {
    tensor::Tensor t(img::DType::u8, {3, 4}, 12);
    img::View v(t.read(), img::Format::gray);
    EXPECT_TRUE(quality(v).blurry);
    EXPECT_TRUE(quality(v).underexposed);
    EXPECT_FALSE(quality(v, {.min_sharpness = 0}).blurry);
    EXPECT_THROW((void)quality(v, {.max_dark = 1.1}), std::invalid_argument);
    EXPECT_THROW((void)quality(v, {.dark = 251}), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)quality(v, {}, stop.get_token()), std::runtime_error);
}

} // namespace didpix::apps::cleaner
