#include <didpix/img/quality.hpp>
#include <gtest/gtest.h>
#include <cmath>
#include <vector>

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

TEST(Quality, ReflectedVarianceOnPaddedAndSingletonImages) {
    for (const unsigned width : {1u, 2u, 3u, 17u, 2049u, 2050u, 2051u, 4099u}) {
        for (const unsigned height : {1u, 2u, 7u}) {
            const size_t pitch = width + 13;
            tensor::Tensor input(DType::u8, {height, pitch}, height * pitch);
            auto data = input.write().flat();
            for (size_t i = 0; i < data.size(); ++i) {
                data[i] = std::byte((i * 37 + i / 13) % 256);
            }
            const auto a = View(input.read(), Format::gray).roi(3, 0, width, height);
            // Explicit reflected sampling and two-pass centered variance.
            const auto reflect = [](int p, int n) {
                return n == 1 ? 0 : p < 0 ? -p : p >= n ? 2 * n - p - 2 : p;
            };
            const auto value = [&](int x, int y) {
                return int(data[reflect(y, height) * pitch + 3 + reflect(x, width)]);
            };
            std::vector<int> response;
            double total = 0;
            for (int y = 0; y < a.rows(); ++y) {
                for (int x = 0; x < a.cols(); ++x) {
                    const int v = value(x - 1, y) + value(x + 1, y) + value(x, y - 1) +
                                  value(x, y + 1) - 4 * value(x, y);
                    response.push_back(v);
                    total += v;
                }
            }
            const double mean = total / response.size();
            double centered = 0;
            for (int v : response) {
                centered += (v - mean) * (v - mean);
            }
            EXPECT_NEAR(sharpness(a), centered / response.size(), 1e-7) << width << " x " << height;
        }
    }
}

TEST(Quality, MaximalResponsesAcrossMultipleBlocks) {
    constexpr size_t width = 8194;
    tensor::Tensor input(DType::u8, {2, width}, 2 * width);
    auto data = input.write().flat();
    for (size_t i = 0; i < width; ++i) {
        data[i] = std::byte((i % 2) * 255);
        data[width + i] = std::byte(255) ^ data[i];
    }
    EXPECT_DOUBLE_EQ(sharpness(View(input.read(), Format::gray)), 1020. * 1020.);
}

} // namespace didpix::img
