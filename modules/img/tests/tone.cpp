#include <didpix/img/tone.hpp>
#include <gtest/gtest.h>

namespace didpix::img {

TEST(Tone, TransferAndAlpha) {
    auto inverse = curve(-1, 1);
    EXPECT_EQ(inverse[20], 235);
    EXPECT_EQ(curve(1, 0, 2)[128], 64);
    EXPECT_EQ(curve(2)[180], 255);
    EXPECT_THROW((void)curve(1, 0, 0), std::invalid_argument);
    tensor::Tensor a(DType::u8, {1, 1, 4}, 4), b(DType::u8, {1, 1, 4}, 4);
    a.write().flat()[3] = std::byte{23};
    tone({a.read(), Format::rgba}, {b.write(), Format::rgba},
         std::array{inverse, curve(), inverse});
    EXPECT_EQ(b.read().flat()[0], std::byte{255});
    EXPECT_EQ(b.read().flat()[1], std::byte{0});
    EXPECT_EQ(b.read().flat()[3], std::byte{23});
}

TEST(Tone, GrayFromRedAndBadCurves) {
    tensor::Tensor a(DType::u8, {1, 1, 3}, 3), b(DType::u8, {1, 1, 3}, 3);
    a.write().flat()[0] = std::byte{255};
    View src(a.read(), Format::rgb);
    Writable dst(b.write(), Format::rgb);
    saturation(src, dst, 0);
    for (auto v : dst.bytes()) {
        EXPECT_EQ(v, std::byte{76});
    }
    EXPECT_THROW(tone(src, dst, {}), std::invalid_argument);
    EXPECT_THROW(saturation(src, dst, -1), std::invalid_argument);
}

} // namespace didpix::img
