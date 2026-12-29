#include <didpix/apps/doctor/spatial.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::apps::doctor {

TEST(Spatial, NonfiniteUsesSourceIndexAcrossBlocks) {
    std::vector<geo::Point3> p(258);
    std::vector<data::Id> ids;
    for (std::size_t i = 0; i < p.size(); ++i) {
        ids.push_back(900 + i);
    }
    std::vector<std::uint8_t> present(258, 1);
    present[255] = 0;
    p[255].x = p[256].z = NAN;
    scene::Attributes attrs({1, 3, 7}, p.size(), {}, ids);
    Report r({1, 1});
    points(r, {{1, 2}, 1}, attrs, p, present);
    ASSERT_EQ(r.total(), 1u);
    EXPECT_EQ(r.findings()[0].where.detail, 1156u);
    EXPECT_EQ(r.findings()[0].where.subject, 3u);
}

TEST(Spatial, GapsStaleVersionsAndUnitsAreIndependent) {
    scene::Sensor laser{8, 1, scene::Kind::lidar, {1, .001}};
    scene::History history(laser, {{3, 0, 0, 10, geo::Pose(laser.frame, {2})}});
    scene::Trajectory poses(8, {{0, 1, geo::Pose({2}, {3})}});
    Observation rows[]{{{{1, 3}, 1}, {8, 1, 7}, 0, 1, 2, 1.},
                       {{{1, 4}, 1}, {8, 1, 7}, 0, 10, 3, .001}};
    Report r({1, 1});
    observations(r, rows, history, &poses);
    auto f = r.findings();
    ASSERT_EQ(f.size(), 5u);
    EXPECT_EQ(f[0].rule, Rule::stale_calibration);
    EXPECT_EQ(f[1].rule, Rule::units);
    EXPECT_EQ(f[2].rule, Rule::missing_calibration);
    EXPECT_EQ(f[3].rule, Rule::missing_pose);
    EXPECT_EQ(f[4].rule, Rule::duplicate_sweep);
    EXPECT_EQ(f[4].where.peer, rows[0].sample);
}

TEST(Spatial, TrackCutsResetTheGap) {
    auto shape = std::make_shared<const ann::Attachment>(
        ann::Attachment{1, {5, 1}, 2, {1}, geo::XYXY{0, 0, 1, 1}});
    ann::Keyframe keys[]{
        {{0, 1}, 1, shape}, {{1, 99}, 99, shape}, {{1, 111}, 111, shape}, {{1, 111}, 112, shape}};
    Report r({1, 1});
    track(r, {{1, 3}, 1}, 9, 5, keys, 10);
    ASSERT_EQ(r.total(), 2u);
    EXPECT_EQ(r.findings()[0].where.detail, 2u);
    EXPECT_EQ(r.findings()[1].where.detail, 3u);
}

} // namespace didpix::apps::doctor
