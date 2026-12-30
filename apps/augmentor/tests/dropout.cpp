#include <didpix/apps/augmentor/dropout.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Dropout, SeparateMissingAndDeliberatelyRemovedSensors) {
    std::array samples{scene::Sample{5, 20}};
    std::array missing{scene::Sample{9, 20, 0, false}};
    scene::Rig rig({scene::Series({4, 1, scene::Kind::camera, {1}}, samples),
                    scene::Series({4, 2, scene::Kind::lidar, {2}}, missing)});
    auto choice = dropout(rig, {}, 1);
    std::array queries{scene::Query{0, 20, 0}};
    auto result = observe(rig, queries, choice);
    EXPECT_EQ(result[0].state, pipe::Availability::dropped);
    EXPECT_EQ(result[0].match.record->sample.id, 5u);
    EXPECT_EQ(result[1].state, pipe::Availability::missing);
    EXPECT_TRUE(dropout(rig, {}, 0).sensors.empty());
    EXPECT_THROW((void)observe(rig, queries, choice, 1), std::length_error);
}

TEST(Dropout, PreserveSparseIdentitiesAndSelectionVisibility) {
    std::array points{geo::Point3{1, 2, 3}, geo::Point3{3, 4, 5}, geo::Point3{1, 1, 1}};
    scene::Source src{1, 2, 3};
    scene::Attributes attrs(src, 3, {}, {90, 40, 10});
    std::uint8_t valid[]{1, 1, 0};
    scene::Sweep sweep{points, attrs, geo::Pose({1}, {1}), valid};
    auto none = density(sweep, {}, 0);
    EXPECT_EQ(none.removed, (std::vector<scene::Id>{90, 40}));
    EXPECT_EQ(none.before.missing, 1u);
    auto all = density(sweep, {}, 1);
    EXPECT_EQ(all.retained, (std::vector<scene::Id>{40, 90}));
    ann::Attachment shape{7,
                          {8, 1},
                          2,
                          {1, ann::SpaceKind::physical, src},
                          ann::Selection{ann::Element::point, {10, 40}}};
    pipe::Label l{{1, 2}, shape, 4};
    EXPECT_EQ(selection(all, l, {1, 2}).evidence.visibility, .5);
    shape.space.view.reset();
    EXPECT_THROW((void)selection(all, l, {1, 2}), std::invalid_argument);
    EXPECT_THROW((void)density(sweep, {}, 1.1), std::invalid_argument);
}

TEST(Dropout, PreventCrossSceneReplayWithSameNumericSensorId) {
    std::array samples{scene::Sample{1, 8}};
    scene::Rig a({scene::Series({1, 3, scene::Kind::camera, {1}}, samples)});
    scene::Rig b({scene::Series({2, 3, scene::Kind::camera, {1}}, samples)});
    auto choice = dropout(a, {}, 1);
    EXPECT_THROW((void)observe(b, {}, choice), std::invalid_argument);
}

} // namespace didpix::apps::augmentor
