#include <didpix/apps/evaluator/threshold.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

namespace {

Detection scored(eval::Split split, eval::Id dataset, double correct = .8, bool complete = true) {
    data::Ref a{{dataset, 1}, 2};
    geo::XYXY z{0, 0, 2, 2}, extra{4, 0, 6, 2};
    Predictions p{{2, 1}, {a}, {{{a, 2, 7, z}, correct}, {{a, 4, 7, extra}, .2}}, complete};
    Labels t{{3, 1}, {a}, {{{a, 1, 7, z}}}};
    return Detection(Evidence(Roster({dataset, 1}, split, {{a, 1, 1}}), {{}, {7}}, p, t));
}

} // namespace

TEST(Threshold, FreezeValidationDecisionBeforeTest) {
    auto v = scored(eval::Split::validation, 1);
    Thresholds policy(v, {1, 2});
    EXPECT_EQ(policy.decisions().at(7).cutoff, .8);
    auto score = policy.test(scored(eval::Split::test, 2, .75)).at(7);
    EXPECT_EQ(score.counts, (eval::Counts{0, 0, 1}));
    EXPECT_EQ(score.cost, 2);
    EXPECT_THROW((void)policy.test(scored(eval::Split::test, 1)), std::invalid_argument);
    EXPECT_THROW((void)Thresholds(scored(eval::Split::test, 2), {1, 1}), std::invalid_argument);
    EXPECT_THROW((void)Thresholds(scored(eval::Split::train, 2), {1, 1}), std::invalid_argument);
}

TEST(Threshold, CalibrationUsesOnlyCompleteScores) {
    auto r = calibration(scored(eval::Split::validation, 1), 7, 2);
    EXPECT_NEAR(*r.ece.value, .2, 1e-12);
    EXPECT_NEAR(*r.brier.value, .04, 1e-12);
    EXPECT_EQ(r.risk.at(0).coverage, .5);
    EXPECT_EQ(r.risk.at(1).risk, .5);
    EXPECT_THROW((void)calibration(scored(eval::Split::test, 1, .8, false), 7),
                 std::invalid_argument);
}

TEST(Threshold, RejectAllRemainsDifferentFromScoreOne) {
    data::Ref a{{1, 1}, 1}, b{{1, 2}, 1};
    auto run = [](data::Ref ref, eval::Split split) {
        Object o{ref, 1, 7, geo::XYXY{0, 0, 1, 1}};
        return Detection(Evidence(Roster({}, split, {{ref, 1, 1}}), {{}, {7}},
                                  {{}, {ref}, {{o, 1}}}, {{}, {ref}, {}}));
    };
    Thresholds policy(run(a, eval::Split::validation), {1, 1});
    EXPECT_FALSE(policy.decisions().at(7).cutoff);
    auto point = policy.test(run(b, eval::Split::test)).at(7);
    EXPECT_EQ(point.counts.fp, 0u);
    EXPECT_EQ(point.rates.precision.reason, eval::Missing::no_predictions);
}

} // namespace didpix::apps::evaluator
