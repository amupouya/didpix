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

} // namespace didpix::apps::review
