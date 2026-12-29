#include <didpix/apps/cleaner/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

TEST(Spatial, RadiusCrossesSignedCellsAndIgnoresCopies) {
    scene::Point cloud[]{{{-.1, 0, 0}, {{}, 8}},
                         {{.1, 0, 0}, {{}, 10}},
                         {{8, 0, 0}, {{}, 17}},
                         {{8, 0, 0}, {{}, 5}}};
    auto found = points(cloud, .25);
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0].ref.index, 5u);
    EXPECT_EQ(found[0].duplicate_of, cloud[2].ref);
    EXPECT_EQ(found[1].fault, Fault::isolated);
    EXPECT_EQ(found[1].ref.index, 17u);
    EXPECT_THROW((void)points(cloud, .25, 1, 0), std::length_error);
    EXPECT_THROW((void)points(cloud, 0), std::invalid_argument);
}

TEST(Spatial, SignedDepthResidualAndIncompleteReference) {
    std::vector<scene::Reading> actual(514, {1, true, 1}), expected = actual;
    actual[0].valid = false;
    expected[512].meters = 1.5;
    expected[513].meters.reset();
    auto issues = depths({1, 2, 3}, 100, actual, expected, .25);
    ASSERT_EQ(issues.size(), 3u);
    EXPECT_EQ(issues[0].fault, Fault::invalid_depth);
    EXPECT_EQ(issues[1].ref.index, 612u);
    EXPECT_EQ(issues[1].residual_m, -.5);
    EXPECT_EQ(issues[2].fault, Fault::unmeasured);
    EXPECT_THROW((void)depths({}, 0, actual, expected, .1, {.output = 2}), std::length_error);
}

} // namespace didpix::apps::cleaner
