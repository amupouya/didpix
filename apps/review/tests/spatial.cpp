#include <didpix/apps/review/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

TEST(Spatial, ResidualsAndHumanOcclusionSurviveBlockBoundary) {
    scene::Optics optics{geo::Camera(10, 10, 5, 5), {20, 20}};
    scene::Alignment alignment{geo::Pose({1}, {2}), 3, 4};
    Observation row{{{{7, 2}, 1, 2, 0, 20},
                     5,
                     ann::Override{ann::Visibility::occluded, 8, 1},
                     ann::Evidence{scene::Sight::visible, 3}},
                    geo::Point3{0, 0, 2},
                    geo::Point2{8, 9},
                    2.5,
                    1,
                    7,
                    9};
    std::vector<Observation> rows(257, row);
    std::vector<Residual> result(rows.size());
    spatial(optics, alignment, rows, result, {4, .25, 18});
    auto &r = result.back();
    EXPECT_EQ(r.pixels, 5);
    EXPECT_EQ(r.meters, .5);
    EXPECT_TRUE(r.depth && r.reprojection && r.gap && r.category);
    EXPECT_TRUE(r.display.stale);
    EXPECT_EQ(r.display.state, ann::Visibility::occluded);
    EXPECT_FALSE(r.visibility);
}

TEST(Spatial, BehindAndMissingDoNotCreateDepthEvidence) {
    scene::Optics optics{geo::Camera(10, 10, 5, 5), {20, 20}};
    scene::Alignment alignment{geo::Pose({1}, {2}), 3, 4};
    Observation rows[]{
        {{{}, 5, ann::Override{ann::Visibility::visible, 8, 1}}, geo::Point3{0, 0, -2}, {}, 2},
        {{{}, {}}, geo::Point3{0, 0, 2}, {}, 2}};
    Residual out[2];
    spatial(optics, alignment, rows, out);
    EXPECT_TRUE(out[0].visibility);
    EXPECT_FALSE(out[0].meters);
    EXPECT_TRUE(out[1].display.missing);
    EXPECT_FALSE(out[1].meters);
    rows[1].view.key.sensor = 2;
    EXPECT_THROW(spatial(optics, alignment, rows, out), std::invalid_argument);
}

TEST(Spatial, DepthUsesMetricCameraFrameOnlyForVisiblePoints) {
    scene::Optics optics{geo::Camera(10, 10, 5, 5), {20, 20}};
    scene::Alignment alignment{geo::Pose({1, .001}, {2}, {}, {0, 0, 1}), 3, 4};
    const Observation row{{{}, 5}, geo::Point3{0, 0, 2000}, {}, 3.25};
    std::vector<Observation> rows(513, row);
    rows[255].point = geo::Point3{10000, 0, 2000};
    rows[256].point.reset();
    rows[511].depth_m.reset();
    rows[512].depth_m = 2.5;
    std::vector<Residual> out(rows.size());
    spatial(optics, alignment, rows, out, {4, .25, 18});
    EXPECT_EQ(out.front().meters, .25);
    EXPECT_FALSE(out.front().depth);
    EXPECT_FALSE(out[255].meters);
    EXPECT_FALSE(out[256].meters);
    EXPECT_FALSE(out[511].meters);
    EXPECT_EQ(out.back().meters, -.5);
    EXPECT_TRUE(out.back().depth);
}

} // namespace didpix::apps::review
