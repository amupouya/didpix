#include <didpix/apps/playground/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Spatial, ClipDisplayInTargetFrameAndRetainPhysicalLabel) {
    pipe::Spatial motion{pipe::Motion::reframe, {7, {1, 2}, geo::Pose({1}, {2}, {}, {3, 0, 0})}};
    geo::Point3 points[]{{2, 0, 1}, {1, 0, 1}};
    geo::Plane plane{{4, 0, 0}, {1, 0, 0}};
    geo::Pose camera({1}, {3});
    ann::Space space{1, ann::SpaceKind::physical, {}, {}, geo::Frame{1}};
    ann::Attachment shape{9, {3, 2}, 1, space, geo::Cuboid{points[0], {1, 2, 3}}};
    pipe::Label label{{1, 2}, shape, 3};
    auto s = spatial(motion, points, {&label, 1}, {&camera, 1}, {&plane, 1});
    EXPECT_EQ(s.source_rows, (std::vector<size_t>{1}));
    EXPECT_EQ(s.cameras[0].apply(s.points[0]), points[1]);
    EXPECT_EQ(std::get<geo::Cuboid>(*s.labels.at(0).geometry).center.x, 5);
    plane.normal = {};
    EXPECT_THROW((void)spatial(motion, points, {}, {}, {&plane, 1}), std::invalid_argument);
}

TEST(Spatial, RecoverAllOriginalIdsFromOneVoxel) {
    geo::Point3 p[]{{.4, 0, 0}, {.7, 0, 0}, {1.4, 0, 0}};
    scene::Attributes a({1, 2, 3}, 3, {}, {10, 4, 30});
    scene::Sweep sweep{p, a, geo::Pose({1}, {1})};
    Cloud c({&sweep, 1}, geo::Grid3({2, 1, 1}, {}, {1, 1, 1}), 3);
    EXPECT_EQ(c.preview().points.size(), 2u);
    ASSERT_EQ(c.members(0).size(), 2u);
    EXPECT_EQ(c.members(0)[0].index, 4u);
    EXPECT_EQ(c.members(0)[1].index, 10u);
    EXPECT_THROW((void)c.members(2), std::out_of_range);
}

} // namespace didpix::apps::playground
