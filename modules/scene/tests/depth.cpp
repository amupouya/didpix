#include <didpix/scene/depth.hpp>
#include <gtest/gtest.h>
#include <array>
#include <cmath>
#include <limits>

namespace didpix::scene {

TEST(Depth, UnitsValidityAndAbsolutePixelCoordinates) {
    std::uint16_t mm[]{1000, 2000, 0, 9, 4000, 5000, 6000, 9};
    float meters[]{1, 2, 0, 4, 5, 6};
    std::uint8_t flags[]{1, 1, 1, 1, 0, 1};
    auto valid = mask::dense(flags, {3, 2});
    Depth a{{1, 2, 3},
            {std::as_bytes(std::span(mm)), tensor::DType::u16, tensor::Layout({2, 3}, {4, 1})},
            Metric{.001},
            valid};
    Depth b{{1, 2, 4},
            {std::as_bytes(std::span(meters)), tensor::DType::f32, tensor::Layout({2, 3})},
            Metric{1},
            valid};
    Optics lens{geo::Camera(2, 2, 0, 0), {3, 2}};
    std::array<std::optional<geo::Point3>, 4> left, right;
    unproject(a, mask::rect(1, 0, 3, 2), lens, left);
    unproject(b, mask::rect(1, 0, 3, 2), lens, right);
    EXPECT_EQ(left, right);
    EXPECT_FALSE(left[1]);
    EXPECT_FALSE(left[2]);
    EXPECT_EQ(left[3], (geo::Point3{6, 3, 6}));
    std::array<Reading, 6> x, y;
    std::array<std::optional<double>, 6> error;
    read_depth(a, mask::rect(0, 0, 3, 2), x);
    read_depth(b, mask::rect(0, 0, 3, 2), y);
    depth_error(x, y, error);
    EXPECT_FALSE(error[4]);
    EXPECT_EQ(error[5], 0);
}

TEST(Depth, RelativeAndStereo) {
    std::int16_t data[]{32, 0, -1};
    Depth d{{},
            {std::as_bytes(std::span(data)), tensor::DType::i16, tensor::Layout({1, 3})},
            Disparity{100, .2, 1. / 16}};
    std::array<Reading, 3> values;
    auto w = mask::rect(0, 0, 3, 1);
    read_depth(d, w, values);
    EXPECT_EQ(values[0].meters, 10.);
    EXPECT_FALSE(values[1].valid);
    EXPECT_FALSE(values[2].meters);
    d.model = Relative{};
    read_depth(d, w, values);
    EXPECT_FALSE(values[0].meters);
    EXPECT_EQ(values[2].raw, -1);
    EXPECT_TRUE(values[2].valid);
    std::array<std::optional<geo::Point3>, 3> points;
    EXPECT_THROW(unproject(d, w, {geo::Camera(1, 1, 0, 0), {3, 1}}, points), std::invalid_argument);
    d.model = Metric{0};
    EXPECT_THROW(read_depth(d, w, values), std::invalid_argument);
}

TEST(Depth, ZBufferOcclusionAndMissingTarget) {
    std::uint8_t samples[]{5, 2, 2, 0, 4};
    float scores[]{.2f, .8f, .3f, 0, 1};
    Depth d{{},
            {std::as_bytes(std::span(samples)), tensor::DType::u8, tensor::Layout({1, 5})},
            Metric{1},
            {},
            buf::View<const float, 2>(std::span(scores), {1, 5})};
    Optics from{geo::Camera(10, 10, 0, 0), {5, 1}}, to{geo::Camera(1, 1, 0, 0), {2, 1}};
    std::array<std::optional<Registered>, 2> out;
    auto result = register_depth(d, from, geo::Pose({1}, {2}), to, out);
    EXPECT_EQ(result.missing, 1u);
    EXPECT_EQ(result.visible, 1u);
    EXPECT_EQ(result.occluded, 3u);
    ASSERT_TRUE(out[0]);
    EXPECT_EQ(out[0]->source_pixel, 1u);
    EXPECT_EQ(out[0]->confidence, .8f);
    EXPECT_FALSE(out[1]);
    scores[2] = 2;
    EXPECT_THROW(register_depth(d, from, geo::Pose({1}, {2}), to, out), std::invalid_argument);
}

TEST(Depth, DirectPlanesRespectSignedRowsAndMissingValues) {
    std::uint16_t pixels[]{65535, 0, 9, 1000, 2500, 9};
    Depth d{
        {},
        {std::as_bytes(std::span(pixels)), tensor::DType::u16, tensor::Layout({2, 2}, {-3, 1}, 3)},
        Metric{.001}};
    std::array<double, 4> raw, meters, confidence;
    std::array<std::uint8_t, 4> valid;
    const auto w = mask::rect(0, 0, 2, 2);
    const DepthPlanes out{raw, valid, meters, confidence};
    read_depth_into(d, w, out);
    EXPECT_EQ(raw, (std::array<double, 4>{1000, 2500, 65535, 0}));
    EXPECT_EQ(valid, (std::array<std::uint8_t, 4>{1, 1, 1, 0}));
    EXPECT_EQ(meters[1], 2.5);
    EXPECT_DOUBLE_EQ(meters[2], 65.535);
    EXPECT_TRUE(std::isnan(meters[3]));
    EXPECT_TRUE(std::isnan(confidence[0]));
    EXPECT_THROW(read_depth_into(d, w, {raw, valid, meters, raw}), std::invalid_argument);
    d.model = Metric{std::numeric_limits<double>::max()};
    EXPECT_THROW(read_depth_into(d, w, out), std::range_error);
    d.model = Metric{std::numeric_limits<double>::denorm_min()};
    read_depth_into(d, w, out);
    EXPECT_EQ(meters[0], 1000 * std::numeric_limits<double>::denorm_min());
}

TEST(Depth, RaysReuseCalibrationAndRetainAbsoluteCropCoordinates) {
    std::uint16_t pixels[]{0, 0, 0, 0, 1000, 2000};
    Depth d{{},
            {std::as_bytes(std::span(pixels)), tensor::DType::u16, tensor::Layout({2, 3})},
            Metric{.001}};
    const Optics camera{geo::Camera(2, 4, 0, 0), {3, 2}};
    const DepthRays rays(camera, 6);
    std::array<double, 6> xyz;
    std::array<std::uint8_t, 2> valid;
    const auto crop = mask::rect(1, 1, 3, 2);
    rays.unproject(d, crop, {xyz, valid});
    EXPECT_EQ(xyz, (std::array<double, 6>{.5, .25, 1, 2, .5, 2}));
    pixels[5] = 0;
    rays.unproject(d, crop, {xyz, valid});
    EXPECT_EQ(valid, (std::array<std::uint8_t, 2>{1, 0}));
    EXPECT_TRUE(std::isnan(xyz[3]) && std::isnan(xyz[4]) && std::isnan(xyz[5]));
    EXPECT_THROW(DepthRays(camera, 5), std::length_error);
    EXPECT_THROW(rays.unproject(d, crop, {{}, valid}), std::invalid_argument);
    EXPECT_THROW(
        rays.unproject(d, crop, {xyz, std::span(reinterpret_cast<std::uint8_t *>(pixels), 2)}),
        std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(DepthRays(camera, 6, stop.get_token()), std::runtime_error);
    EXPECT_THROW(rays.unproject(d, crop, {xyz, valid}, stop.get_token()), std::runtime_error);
    d.model = Relative{};
    EXPECT_THROW(rays.unproject(d, crop, {xyz, valid}), std::invalid_argument);
}

TEST(Depth, PreparedRaysMatchDistortedStereoAndExplicitValidity) {
    std::int16_t pixels[]{4, 4, 8, 2};
    std::uint8_t flags[]{1, 0, 1, 1};
    float scores[]{.25f, .75f, .5f, 1};
    Depth d{{},
            {std::as_bytes(std::span(pixels)), tensor::DType::i16, tensor::Layout({2, 2})},
            Disparity{100, .08, .5},
            mask::dense(flags, {2, 2}),
            buf::View<const float, 2>(std::span(scores), {2, 2})};
    const auto w = mask::rect(0, 0, 2, 2);
    std::array<double, 12> xyz, single;
    std::array<std::uint8_t, 4> valid, ok;
    for (auto lens : {geo::Lens::brown, geo::Lens::fisheye}) {
        const Optics camera{geo::Camera(100, 100, .5, .5, {lens, {.005, 0, 0, 0, 0}}), {2, 2}};
        DepthRays(camera, 4).unproject(d, w, {xyz, valid});
        unproject_into(d, w, camera, {single, ok});
        EXPECT_EQ(ok, valid);
        EXPECT_EQ(valid[1], 0);
        EXPECT_EQ(xyz[2], 4);
        for (auto i : {0, 2, 3}) {
            for (int j = 0; j < 3; ++j) {
                EXPECT_EQ(xyz[3 * i + j], single[3 * i + j]);
            }
        }
    }
    const Optics bad{geo::Camera(1, 1, 0, 0), {4, 1}};
    EXPECT_THROW(DepthRays(bad, 4).unproject(d, w, {xyz, valid}), std::invalid_argument);
}
} // namespace didpix::scene
