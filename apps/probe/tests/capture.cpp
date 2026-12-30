#include <didpix/apps/probe/capture.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Capture, NumericNpyAndWrongCapturePoint) {
    std::array values{1.f, 2.f, 6.f};
    tensor::View v(std::as_bytes(std::span(values)), tensor::DType::f32, tensor::Layout({3}));
    auto a = load(media::encode_npy(v), Site::input);
    auto measured = inspect({a.read(), Site::input});
    EXPECT_EQ(measured.stats.mean, 3);
    EXPECT_EQ(measured.dtype, tensor::DType::f32);
    EXPECT_THROW((void)inspect({v, Site::prediction}), std::invalid_argument);
    EXPECT_THROW((void)load({}, Site::unknown), std::invalid_argument);
}

TEST(Capture, KnownPerChannelQuantization) {
    std::array codes{std::byte{10}, std::byte{12}};
    Capture c{{codes, tensor::DType::u8, tensor::Layout({1, 2})}, Site::input};
    double scales[]{.5, 2.};
    std::int64_t zeros[]{12, 10};
    auto real = decode(c, {scales, zeros, 1});
    auto stats = tensor::stats(real.read());
    EXPECT_EQ(stats.minimum, -1);
    EXPECT_EQ(stats.maximum, 4);
    EXPECT_THROW((void)decode(c, {scales, zeros, 0}), std::invalid_argument);
}

} // namespace didpix::apps::probe
