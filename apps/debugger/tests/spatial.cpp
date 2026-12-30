#include <didpix/apps/debugger/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Spatial, RecoverSparseContributorsWithoutMatchingUnrelatedSensors) {
    scene::Attributes attrs({1, 3, 7}, 2, {}, {95, 12});
    std::array points{geo::Point3{.1, 0, 0}, geo::Point3{.2, 0, 0}};
    scene::Sweep sweep{points, attrs, geo::Pose({1}, {1})};
    auto groups = pipe::thin({&sweep, 1}, geo::Grid3({2, 1, 1}, {}, {1, 1, 1}), 2);
    auto layer = voxel_links(6, {1, 8, 7}, groups);
    auto trace = follow({Kind::voxel, 1, 8, 7, 0}, {&layer, 1}, true);
    ASSERT_EQ(trace.endpoints.size(), 2u);
    EXPECT_EQ(trace.endpoints[0].id, 12u);
    EXPECT_EQ(trace.endpoints[1].id, 95u);
    EXPECT_TRUE(follow({Kind::point, 1, 4, 7, 12}, {&layer, 1}).incomplete);
    groups.offsets.back() = 7;
    EXPECT_THROW((void)voxel_links(6, {1, 8, 7}, groups), std::invalid_argument);
}

TEST(Spatial, DistinguishRecordedTrackLossFromUncapturedFace) {
    Entity track{Kind::track, 1, 3, 7, 9}, box{Kind::box, 1, 4, 8, 10},
        pixel{Kind::pixel, 1, 4, 8, 30};
    Layer stages[]{
        {1, Phase::sync, {{track, box, Status::mapped, pipe::Tick{1, 20}, pipe::Tick{2, 24}}}},
        {2, Phase::projection, {{box, pixel, Status::mapped, {}, {}, 4, geo::Point2{3, 5}}}},
        {3, Phase::postprocess, {{pixel, {}, Status::dropped}}}};
    auto t = follow(track, stages);
    EXPECT_FALSE(t.incomplete);
    EXPECT_TRUE(t.endpoints.empty());
    ASSERT_EQ(t.steps.size(), 3u);
    EXPECT_EQ(t.steps[1].links[0].pixel, (geo::Point2{3, 5}));
    EXPECT_TRUE(follow({Kind::face, 1, 3, 7, 9}, stages).incomplete);
    EXPECT_THROW((void)follow(track, stages, false, {.output = 2}), std::length_error);
}

} // namespace didpix::apps::debugger
