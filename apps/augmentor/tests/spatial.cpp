#include <didpix/apps/augmentor/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Spatial, ReframeAllTargetsAndRetainProjectedPixelAfterCrop) {
    auto movement = motion({1, 3, 4, 0, 9, 0, true}, {1, 4},
                           {pipe::Motion::reframe, {1}, {2}, {0, 0, 1}, {}, {3, 3}});
    geo::Point3 p{0, 0, 5};
    ann::Attachment shape{7,
                          {4, 5},
                          9,
                          {1, ann::SpaceKind::physical, {}, {}, geo::Frame{1}},
                          geo::Cuboid{p, {2, 4, 6}}};
    pipe::Label l{{10, 2}, shape, 2};
    Mapping crop{3, pipe::crop_map({10, 8}, {8, 6}, 2, 1), false};
    View v{{{4, 5, 6}, geo::Pose({1}, {7}), {geo::Camera(10, 10, 5, 4), {10, 8}}}, {&crop, 1}};
    auto r = spatial(movement, {1, 4}, {&p, 1}, {&l, 1}, {&v, 1});
    EXPECT_EQ(r.points[0], (geo::Point3{3, 0, 5}));
    EXPECT_EQ(std::get<geo::Cuboid>(*r.labels[0].geometry).center, r.points[0]);
    auto &camera = r.cameras[0];
    EXPECT_EQ(camera.optics.camera.project(camera.world_to_sensor.apply(r.points[0])),
              (geo::Point2{3, 3}));
    EXPECT_EQ(v.camera.optics.size.width, 10u);
    EXPECT_THROW((void)spatial(movement, {1, 5}, {}), std::invalid_argument);
}

TEST(Spatial, FixedFramePerturbationAndInvalidMotions) {
    Motion m{pipe::Motion::perturb, {1}, {1}, {0, 0, 1}, {}, {-1, 1}};
    auto t = motion({}, {}, m);
    auto other = motion({}, {}, m);
    EXPECT_EQ(t.step.pose.translation(), other.step.pose.translation());
    m.to = {2};
    EXPECT_THROW((void)motion({}, {}, m), std::invalid_argument);
    geo::Point3 p{};
    EXPECT_THROW((void)spatial(t, {}, {&p, 1}, {}, {}, {.bytes = 1}), std::length_error);
}

} // namespace didpix::apps::augmentor
