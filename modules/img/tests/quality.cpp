#include <didpix/img/quality.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::img {

TEST(Quality, ExactExposureAndPSNR) {
    unsigned char p[]{0, 5, 250, 255}, q[]{255, 250, 5, 0};
    View a({std::as_bytes(std::span(p)), DType::u8, tensor::Layout({2, 2})}, Format::gray);
    View b({std::as_bytes(std::span(q)), DType::u8, tensor::Layout({2, 2})}, Format::gray);
    auto e = exposure(a);
    EXPECT_DOUBLE_EQ(e.mean, 127.5);
    EXPECT_DOUBLE_EQ(e.dark, .5);
    EXPECT_DOUBLE_EQ(e.bright, .5);
    EXPECT_DOUBLE_EQ(e.stddev, std::sqrt((127.5 * 127.5 + 122.5 * 122.5) / 2));
    EXPECT_EQ(psnr(a.roi(0, 0, 1, 1), b.roi(0, 0, 1, 1)), 0);
    EXPECT_TRUE(std::isinf(psnr(a, a)));
    EXPECT_THROW((void)exposure(a, 200, 100), std::invalid_argument);
}

TEST(Quality, ImpulseAcrossBothTileSeams) {
    tensor::Tensor input(DType::u8, {260, 516}, 260 * 516);
    View a(input.read(), Format::gray);
    EXPECT_EQ(sharpness(a), 0);
    input.write().flat()[256 * 516 + 512] = std::byte{10};
    // Center -40 and four neighbors +10. Zero mean.
    EXPECT_NEAR(sharpness(a), 2000. / (260 * 516), 1e-12);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)sharpness(a, stop.get_token()), std::runtime_error);
}

} // namespace didpix::img
