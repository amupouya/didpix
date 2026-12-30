#include <didpix/apps/playground/align.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Align, CameraHistoryAndMissingProjectionEvidence) {
    scene::Optics optics{geo::Camera(10, 10, 5, 4), {10, 8}};
    scene::History lidar({1, 1, scene::Kind::lidar, {1}}, {{4, 0, 0, 10, geo::Pose({1}, {4})}});
    scene::History camera({1, 2, scene::Kind::camera, {2}},
                          {{7, 0, 0, 10, geo::Pose({2}, {4}), optics}});
    auto a = align({lidar, {1, 4}}, {camera, {2, 4}});
    ASSERT_TRUE(a);
    geo::Point3 points[]{{0, 0, 5}, {0, 0, -1}, {0, 0, 1}};
    std::uint8_t present[]{1, 1, 0};
    auto p = project(*a, points, present);
    EXPECT_EQ(p.points[0].pixel, (geo::Point2{5, 4}));
    EXPECT_EQ(p.behind, 1u);
    EXPECT_EQ(p.missing, 1u);
    EXPECT_FALSE(align({lidar, {1, 4}}, {camera, {2, 4, 0, true, 8}}));
    std::array<std::byte, 80> bytes{};
    img::View image({bytes, img::DType::u8, tensor::Layout({8, 10})}, img::Format::gray);
    auto r =
        run(Plan(Recipe({}, {{1, Warp{pipe::Crop{2, 1}, 6, 6}}}), describe(image)), {{}, image});
    auto adjusted = adapt(*a, {1, 2, 2}, r);
    EXPECT_EQ(project(adjusted, points).points[0].pixel, (geo::Point2{3, 3}));
}

TEST(Align, DepthHolesAndOriginalPixels) {
    scene::Optics optics{geo::Camera(2, 2, 0, 0), {3, 1}};
    Alignment a{{{1, 2, 3}, {1, 4, 5}, {geo::Pose({1}, {2}), 7, 8}, optics}, optics};
    float values[]{2, 0, 5};
    scene::Depth depth{
        {1, 2, 3},
        {std::as_bytes(std::span(values)), tensor::DType::f32, tensor::Layout({1, 3})},
        scene::Metric{1}};
    auto result = register_depth(a, depth);
    EXPECT_EQ(result.coverage.visible, 2u);
    EXPECT_FALSE(result.pixels[1]);
    EXPECT_EQ(result.pixels[2]->source_pixel, 2u);
    EXPECT_EQ(result.pixels[2]->z_m, 5);
    EXPECT_THROW((void)register_depth(a, depth, {.output = 2}), std::length_error);
}

} // namespace didpix::apps::playground
