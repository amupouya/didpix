#include <didpix/media/depth.hpp>
#include <didpix/media/array.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Depth, StoredUnitsAndPageSelection) {
    std::array<uint16_t, 2> raw{1250, 0};
    tensor::View v(std::as_bytes(std::span(raw)), tensor::DType::u16, tensor::Layout({1, 2}));
    // Independent grayscale PNG and two little-endian TIFF directories.
    constexpr uint8_t png[] = {137, 80,  78,  71,  13,  10,  26, 10, 0,  0,   0,   13,  73,  72,
                               68,  82,  0,   0,   0,   2,   0,  0,  0,  1,   16,  0,   0,   0,
                               0,   129, 217, 252, 21,  0,   0,  0,  13, 73,  68,  65,  84,  120,
                               156, 99,  96,  121, 196, 192, 0,  0,  2,  187, 0,   231, 224, 153,
                               215, 174, 0,   0,   0,   0,   73, 69, 78, 68,  174, 66,  96,  130};
    std::vector<uint8_t> tiff{'I', 'I', 42, 0, 8, 0, 0, 0};
    auto word = [&](uint16_t x) {
        tiff.push_back(x & 255);
        tiff.push_back(x >> 8);
    };
    for (unsigned page = 0; page < 2; ++page) {
        word(8);
        auto tag = [&](uint16_t id, uint16_t value) {
            word(id);
            word(3);
            word(1);
            word(0);
            word(value);
            word(0);
        };
        tag(256, 2);
        tag(257, 1);
        tag(258, 16);
        tag(259, 1);
        tag(262, 1);
        tag(273, 212 + 4 * page);
        tag(278, 1);
        tag(279, 4);
        word(page ? 0 : 110);
        word(0);
    }
    word(0);
    word(0);
    word(1250);
    word(0);
    auto np = encode_npy(v);
    for (auto file :
         {std::as_bytes(std::span<const uint8_t>(png)),
          std::as_bytes(std::span<const uint8_t>(tiff)), std::span<const std::byte>(np)}) {
        auto f = read_depth_plane(io::Reader(file), {}, scene::Metric{.001},
                                  probe(io::Reader(file)) == Format::tiff ? 1 : 0);
        scene::Reading samples[2];
        scene::read_depth(f.view(), {{0, 0, 0}, {2, 1, 1}}, samples);
        EXPECT_EQ(samples[0].meters, 1.25);
        EXPECT_FALSE(samples[1].valid);
    }
}

TEST(Depth, StereoConfidenceAndSeparateColorSensor) {
    DepthFrame f{{1, 2, UINT64_MAX},
                 tensor::Tensor(tensor::DType::u8, {1, 2}, 2),
                 scene::Disparity{100, .2, .0625},
                 {1, 0},
                 {.75f, .5f},
                 ColorSample{{1, 7, 8}, tensor::Tensor(tensor::DType::u8, {1, 1, 3}, 3)}};
    f.raw.write().flat()[0] = std::byte{32};
    f.raw.write().flat()[1] = std::byte{8};
    auto b = encode_depth(f);
    auto d = read_depth(io::Reader(b));
    EXPECT_EQ(d.source, f.source);
    ASSERT_TRUE(d.color);
    EXPECT_EQ(d.color->source.sensor, 7u);
    scene::Reading r[2];
    scene::read_depth(d.view(), {{0, 0, 0}, {2, 1, 1}}, r);
    EXPECT_EQ(r[0].meters, 10);
    EXPECT_EQ(r[0].confidence, .75f);
    EXPECT_FALSE(r[1].valid);
    EXPECT_EQ(r[1].raw, 8);
    EXPECT_THROW((void)read_depth(io::Reader(b), {.decoded = 32}), std::length_error);
}

TEST(Depth, NoInventedUnitsOrInvalidMasks) {
    DepthFrame f{{}, tensor::Tensor(tensor::DType::f32, {1, 2}, 8)};
    auto b = encode_depth(f);
    auto d = read_depth(io::Reader(b));
    EXPECT_TRUE(std::holds_alternative<scene::Relative>(d.model));
    f.valid = {1, 2};
    EXPECT_THROW((void)encode_depth(f), Corrupt);
    f.valid = {1};
    EXPECT_THROW((void)encode_depth(f), Corrupt);
    f.valid = {};
    f.confidence = {1, -1};
    EXPECT_THROW((void)encode_depth(f), Corrupt);
}

} // namespace didpix::media
