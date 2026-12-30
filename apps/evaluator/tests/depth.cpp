#include <didpix/apps/evaluator/depth.hpp>
#include <gtest/gtest.h>

#include <cmath>

namespace didpix::apps::evaluator {

TEST(Depth, KeepPixelLocationAndWeightByValidPairs) {
    data::Ref a{{1, 1}, 2}, b{{1, 2}, 1};
    Roster roster({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}});
    scene::Reading truth[]{
        {2000, true, 2, {}}, {2, true, 2, {}}, {2, true, 2, {}}, {2, true, 2, {}}};
    scene::Reading pred[]{{2, true, 2, {}}, {}, {2, true, 2, {}}, {1, true, 1, {}}};
    DepthPair pairs[]{{a, {4, 2}, 2, 2, pred, truth}, {b, {4, 2}, 1, 1, {pred, 1}, {truth, 1}}};
    auto result = depth(roster, pairs);
    EXPECT_EQ(result.coverage.value, .8);
    EXPECT_EQ(result.mae_m.value, .25);
    EXPECT_DOUBLE_EQ(result.rmse_m.value.value(), .5);
    EXPECT_EQ(result.samples.front().worst->x, 1u);
    EXPECT_EQ(result.samples.front().worst->y, 1u);
    EXPECT_EQ(result.samples.front().worst->signed_error_m, -1);
}

TEST(Depth, RejectRelativeScaleAndTruncatedGrid) {
    data::Ref a{{1, 1}, 1};
    Roster roster({}, eval::Split::test, {{a, 1, 1}});
    scene::Reading relative{3, true, {}, {}}, truth{2, true, 2, {}};
    DepthPair pair{a, {}, 1, 1, {&relative, 1}, {&truth, 1}};
    EXPECT_THROW((void)depth(roster, {&pair, 1}), std::invalid_argument);
    pair.width = 2;
    EXPECT_THROW((void)depth(roster, {&pair, 1}), std::invalid_argument);
}

TEST(Depth, RequirePinnedCalibrationAndReportMissingDepth) {
    data::Ref a{{1, 1}, 1};
    Roster roster({}, eval::Split::test, {{a, 1, 1, data::Version{3, 1}}});
    scene::Reading missing{};
    DepthPair pair{a, {3, 2}, 1, 1, {&missing, 1}, {&missing, 1}};
    EXPECT_THROW((void)depth(roster, {&pair, 1}), std::invalid_argument);
    pair.calibration.revision = 1;
    auto d = depth(roster, {&pair, 1});
    EXPECT_EQ(d.rmse_m.reason, eval::Missing::no_matches);
    EXPECT_EQ(d.coverage.reason, eval::Missing::no_references);
}

} // namespace didpix::apps::evaluator
