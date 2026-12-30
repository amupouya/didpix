#include <didpix/apps/inference/spatial.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Spatial, MissingSensorAndTimeGapAreDistinct) {
    scene::Rig rig(
        {scene::Series({1, 1, scene::Kind::camera, {1}}, std::array{scene::Sample{1, 10}}),
         scene::Series({1, 2, scene::Kind::depth, {2}}, {})});
    std::array<scene::Query, 2> queries{{{0, 10, 0}, {0, 14, 3}}};
    auto result = spatial(rig, queries);
    EXPECT_EQ(result.at(0).state, Availability::ready);
    EXPECT_EQ(result.at(1).state, Availability::missing);
    EXPECT_EQ(result.at(2).state, Availability::time_gap);
    EXPECT_EQ(result.at(2).match.distance_ns, 4u);
    EXPECT_THROW((void)spatial(rig, queries, 3), std::length_error);
}

TEST(Spatial, VersionedLidarBoxesLandInTheCameraFrame) {
    scene::Sensor lidar{1, 1, scene::Kind::lidar, {1}}, cam{1, 2, scene::Kind::camera, {2}};
    std::array samples{scene::Sample{8, 5}};
    scene::Rig rig({scene::Series(lidar, samples), scene::Series(cam, samples)});
    auto obs = spatial(rig, std::array{scene::Query{0, 5, 0}});
    scene::History a(lidar, {{4, 0, 0, 10, {{1}, {3}, {}, {2, 0, 0}}}}),
        b(cam, {{5, 0, 0, 10, {{2}, {3}}}});
    std::array row{1.f, 0.f, 0.f, 2.f, 2.f, 2.f, 0.f, .75f, 0.f};
    auto p = test::saved().profile;
    auto mapped = map_boxes({row, 1, 9}, p->classes, predict::Anchor::center, obs[0], a, obs[1], b);
    ASSERT_TRUE(mapped);
    EXPECT_EQ(mapped->boxes.at(0).box.center.x, 3);
    EXPECT_EQ(mapped->boxes[0].frame.id, 2u);
    EXPECT_EQ(mapped->alignment.from_version, 4u);
    obs[0].match.record->sample.calibration = 99;
    EXPECT_FALSE(map_boxes({row, 1, 9}, p->classes, predict::Anchor::center, obs[0], a, obs[1], b));
}

TEST(Spatial, PreserveQueryMajorOrderAcrossChunkAndTail) {
    scene::Rig rig(
        {scene::Series({1, 1, scene::Kind::camera, {1}}, std::array{scene::Sample{1, 10}}),
         scene::Series({1, 2, scene::Kind::depth, {2}}, {})});
    std::vector<scene::Query> queries;
    for (int i = 0; i < 1027; ++i) {
        queries.push_back({0, i, 0});
    }
    const auto out = spatial(rig, queries);
    ASSERT_EQ(out.size(), 2054u);
    for (size_t i = 0; i < queries.size(); ++i) {
        EXPECT_EQ(out[2 * i].query.time, queries[i].time);
        EXPECT_EQ(out[2 * i].match.sensor, 1u);
        EXPECT_EQ(out[2 * i].state, i == 10 ? Availability::ready : Availability::time_gap);
        EXPECT_EQ(out[2 * i + 1].query.time, queries[i].time);
        EXPECT_EQ(out[2 * i + 1].state, Availability::missing);
    }
    EXPECT_TRUE(spatial(rig, {}).empty());
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)spatial(rig, queries, 2054, stop.get_token()), std::runtime_error);
}

} // namespace didpix::apps::inference
