#include <didpix/pipe/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::pipe {

TEST(Sensors, RepeatedTimestampsAndUnavailableSweepsRemainDistinct) {
    std::array samples{scene::Sample{5, 20}, scene::Sample{2, 20}};
    std::array missing{scene::Sample{9, 20, 0, false}};
    scene::Rig rig({scene::Series({4, 1, scene::Kind::camera, {1}}, samples),
                    scene::Series({4, 2, scene::Kind::lidar, {2}}, missing)});
    std::array queries{scene::Query{0, 20, 0}, scene::Query{0, 23, 1}};
    auto result = synchronize(rig, queries, std::array<scene::Id, 1>{1}, 4);
    ASSERT_EQ(result.size(), 4u);
    EXPECT_EQ(result[0].state, Availability::dropped);
    ASSERT_TRUE(result[0].match.record);
    EXPECT_EQ(result[0].match.record->sample.id, 2u);
    EXPECT_EQ(result[1].state, Availability::missing);
    EXPECT_EQ(result[2].state, Availability::missing);
    EXPECT_THROW((void)synchronize(rig, queries, {}, 3), std::length_error);
    EXPECT_THROW((void)synchronize(rig, queries, std::array<scene::Id, 1>{9}, 4),
                 std::invalid_argument);
}

TEST(Sensors, TwoCameraBaselineAndVersionGap) {
    const scene::Optics optics{geo::Camera(100, 100, 50, 40), {100, 80}};
    const scene::History lidar({1, 1, scene::Kind::lidar, {1}},
                               {{4, 0, 0, 10, geo::Pose({1}, {4})}});
    const scene::History left({1, 2, scene::Kind::camera, {2}},
                              {{7, 0, 0, 10, geo::Pose({2}, {4}), optics}});
    const scene::History right({1, 3, scene::Kind::camera, {3}},
                               {{8, 0, 0, 10, geo::Pose({3}, {4}, {}, {1, 0, 0}), optics}});
    const std::array points{geo::Point3{1, 0, 5}, geo::Point3{0, 0, -1}, geo::Point3{12, 0, 1}};
    const SensorSample source{lidar, {1, 4}};
    for (const auto camera : {&left, &right}) {
        auto link = camera_link(source, {*camera, {2, 4}});
        ASSERT_TRUE(link);
        std::array<scene::Projection, 3> result;
        project(*link, points, result);
        EXPECT_EQ(result[0].pixel, (geo::Point2{camera == &left ? 70. : 50., 40}));
        EXPECT_EQ(result[1].status, scene::Sight::behind);
        EXPECT_EQ(result[2].status, scene::Sight::outside);
    }
    EXPECT_FALSE(camera_link(source, {left, {2, 4, 0, true, 8}}));
    auto cropped = camera_image(optics, crop_map({100, 80}, {80, 70}, 10, 5));
    EXPECT_EQ(cropped.camera.project({0, 0, 5}), (geo::Point2{40, 35}));
}

TEST(Sensors, MetricDepthHolesAndSourceIdentity) {
    const scene::Optics optics{geo::Camera(2, 2, 0, 0), {3, 1}};
    CameraLink link{{1, 2, 3}, {1, 4, 5}, {geo::Pose({1}, {2}), 7, 8}, optics};
    std::array<float, 3> meters{1, 0, 3};
    scene::Depth depth{
        {1, 2, 3},
        {std::as_bytes(std::span(meters)), tensor::DType::f32, tensor::Layout({1, 3})},
        scene::Metric{1}};
    std::array<std::optional<scene::Registered>, 3> result;
    auto report = align_depth(link, depth, optics, result);
    EXPECT_EQ(report.visible, 2u);
    EXPECT_FALSE(result[1]);
    ASSERT_TRUE(result[2]);
    EXPECT_EQ(result[2]->source_pixel, 2u);
    EXPECT_EQ(result[2]->z_m, 3);
    ++depth.source.sample;
    EXPECT_THROW((void)align_depth(link, depth, optics, result), std::invalid_argument);
}

} // namespace didpix::pipe
