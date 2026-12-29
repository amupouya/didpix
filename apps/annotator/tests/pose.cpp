#include <didpix/apps/annotator/pose.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Pose, MirrorCarriesOcclusionAndMissingLocation) {
    ann::Skeleton s({{1, "left", 2, true}, {2, "right", 1, true}});
    Joint joints[]{{1, geo::Point2{3, 5}, ann::Visibility::occluded},
                   {2, {}, ann::Visibility::outside}};
    auto result = pose(s, joints, 10);
    ASSERT_EQ(result.geometry.size(), 1u);
    EXPECT_EQ(result.geometry[0].id, 2u);
    EXPECT_EQ(result.geometry[0].point, (geo::Point2{7, 5}));
    EXPECT_EQ(result.observations[1].visibility, ann::Visibility::occluded);
    EXPECT_EQ(result.missing, (std::vector<ann::LandmarkId>{1}));
}

TEST(Pose, RejectUnknownOrDuplicateJoints) {
    ann::Skeleton s({{1, "nose"}, {2, "neck"}});
    Joint joints[]{{1, {}, ann::Visibility::unknown}, {1, {}, ann::Visibility::lost}};
    EXPECT_THROW((void)pose(s, joints), std::invalid_argument);
    joints[1].id = 7;
    EXPECT_THROW((void)pose(s, joints), std::invalid_argument);
}

} // namespace didpix::apps::annotator
