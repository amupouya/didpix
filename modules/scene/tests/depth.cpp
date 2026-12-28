#include <didpix/scene/depth.hpp>
#include <gtest/gtest.h>
#include <array>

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

} // namespace didpix::scene
