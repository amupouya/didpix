#include <didpix/apps/evaluator/pose.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Pose, MissingAndOccludedLandmarksHaveDifferentDenominators) {
    data::Ref a{{1, 1}, 2};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    eval::Joint<geo::Point2> joints[]{{1, {0, 0}, geo::Point2{3, 4}},
                                      {2, {0, 0}, {}},
                                      {3, {0, 0}, geo::Point2{0, 0}, eval::Visibility::occluded}};
    Landmarks<geo::Point2> rows[]{{{a, 2}, joints}};
    auto r = pose(roster, rows, 5);
    EXPECT_EQ(r.pck.value, .5);
    EXPECT_EQ(r.mean_distance.value, 5);
    EXPECT_EQ(pose(roster, rows, 5, true).coverage.value, 2. / 3);
}

TEST(Pose, KeepSpatialUnitsAndRejectRepeatedSubjects) {
    data::Ref a{{1, 1}, 2};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    eval::Joint<geo::Point3> joints[]{{5, {0, 0, 0}, geo::Point3{0, 0, 10}}};
    Landmarks<geo::Point3> rows[]{{{a, 7}, joints}, {{a, 7}, joints}};
    auto r = pose(roster, {rows, 1}, {5, .1}, 1);
    EXPECT_EQ(r.mean_distance.value, 1);
    EXPECT_EQ(r.subjects[0].score.worst, 5u);
    EXPECT_THROW((void)pose(roster, rows, {5, .1}, 1), std::invalid_argument);
    Transform t{{a, 7}, geo::Pose({1}, {2}, {}, {3, 4, 0}), geo::Pose({1}, {2})};
    EXPECT_EQ(rigid(roster, {&t, 1}).at(0).error.meters, 5);
}

} // namespace didpix::apps::evaluator
