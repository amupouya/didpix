#include <didpix/apps/annotator/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Spatial, MillimeterCuboidAndMissingCameraKeepOverrides) {
    ann::Space space{1, ann::SpaceKind::physical, scene::Source{2, 3, 4}, 5, geo::Frame{1, .001}};
    ann::Attachment box{6, {7, 8}, 9, space, geo::Cuboid{{0, 0, 2000}, {1000, 1000, 1000}}};
    Camera camera{{{{7, 8}, 2, 4, 0, 1}, 2, ann::Override{ann::Visibility::occluded, 1, 1}},
                  scene::Alignment{geo::Pose({1, .001}, {2}), 5, 6},
                  scene::Optics{geo::Camera(10, 10, 5, 5), {20, 20}}};
    auto moved = reposition(box, camera, {10, 5});
    EXPECT_DOUBLE_EQ(moved.center.x, 1000);
    EXPECT_EQ(moved.center.z, 2000);
    box.geometry = moved;
    Camera views[]{camera, camera};
    views[1].observation.sample.reset();
    auto result = project(box, views, 2);
    EXPECT_EQ(result[0].display.state, ann::Visibility::occluded);
    EXPECT_EQ(result[0].observation.projection->calibration, 6u);
    EXPECT_TRUE(result[0].corners.has_value());
    EXPECT_TRUE(result[1].display.missing);
    EXPECT_FALSE(result[1].corners);
    views[0].alignment->from_version++;
    EXPECT_THROW((void)project(box, views, 2), std::invalid_argument);
    EXPECT_THROW((void)lift(camera, {1, 2}, 0), std::invalid_argument);
}

TEST(Spatial, OriginalMeshAndLidarIdsOnly) {
    scene::Source view{1, 2, 3};
    scene::Ref refs[]{{view, 91}, {view, 7}, {view, 7}};
    for (auto kind : {ann::Element::face, ann::Element::point, ann::Element::vertex}) {
        ann::Elements ids(view, kind, std::vector<scene::Id>{7, 91});
        auto selection = select(ids, kind, view, refs, 3);
        EXPECT_EQ(selection.ids, (std::vector<scene::Id>{7, 91}));
        EXPECT_THROW((void)select(ids, kind, {1, 2, 8}, refs, 3), std::invalid_argument);
    }
}

} // namespace didpix::apps::annotator
