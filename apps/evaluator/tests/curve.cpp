#include <didpix/apps/evaluator/curve.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

namespace {

Evidence inputs(bool full) {
    data::Ref a{{1, 1}, 2}, b{{1, 2}, 1};
    Object truth{a, 1, 7, geo::XYXY{0, 0, 2, 2}}, half{a, 3, 7, geo::XYXY{0, 0, 1, 2}},
        extra{b, 1, 7, geo::XYXY{0, 0, 2, 2}};
    Protocol policy{{}, {7}};
    policy.matching.confidence = .95;
    return {Roster({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}}),
            policy,
            {{}, {a, b}, {{extra, .9}, {half, .5}}, full},
            {{}, {a, b}, {{truth}}}};
}

} // namespace

TEST(Curve, AverageAcrossLevelsBeforeDisplayCutoff) {
    double levels[]{.5, .75};
    auto grid = curves(inputs(true), levels, {}, 0);
    ASSERT_EQ(grid.levels.size(), 2u);
    EXPECT_EQ(grid.levels[0].summary.classes.at(7).ap.value, .5);
    EXPECT_EQ(grid.levels[1].summary.map.value, 0);
    EXPECT_EQ(grid.map.value, .25);
    EXPECT_EQ(grid.samples, 2u);
}

TEST(Curve, RefuseFilteredPredictionsAndUnorderedGrids) {
    double levels[]{.5, .5};
    EXPECT_THROW((void)curves(inputs(true), levels), std::invalid_argument);
    EXPECT_THROW((void)curves(inputs(false), {levels, 1}), std::invalid_argument);
    EXPECT_THROW((void)curves(inputs(true), levels, {.output = 1}), std::length_error);
}

TEST(Curve, CancellationAndResourceLimits) {
    auto evidence = inputs(true);
    double levels[]{.5, .75};
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)curves(evidence, levels, {.stop = stop.get_token()}), data::Cancelled);
    EXPECT_THROW((void)curves(evidence, levels, {.bytes = 1}), std::length_error);
    EXPECT_EQ(curves(evidence, levels, {.bytes = 4096}).map.value, .25);
}

} // namespace didpix::apps::evaluator
