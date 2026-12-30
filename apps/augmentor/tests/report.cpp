#include <didpix/apps/augmentor/report.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Report, RareClassAndFirstLossDenominatorsAcrossSeeds) {
    Assessment a{{{{1, 7}, 3}, 100, 100, img::Format::gray}, {5, 1}, {44}, 1, 2, {}, {8, 4}};
    Outcome rare{{{7, 3}, {12, 1}, 2, 1, 7, {}},
                 {40, geo::Point2{90, 10}},
                 {12, 7, ann::Action::drop, ann::Reason::visibility},
                 8,
                 false,
                 .2,
                 8};
    auto other = rare;
    other.witness.object.id = 3;
    other.witness.category = 2;
    other.decision.action = ann::Action::keep;
    a.rows = {rare, other};
    auto b = a;
    b.seed.seed = 45;
    b.rows[0].decision.action = ann::Action::keep;
    Assessment runs[]{a, b};
    auto r = report(runs);
    EXPECT_EQ(r.classes.at(7).survival(), .5);
    EXPECT_EQ(r.scales.at(Scale::small).entered, 4u);
    EXPECT_EQ(r.locations.at(2).dropped, 1u);
    EXPECT_EQ(r.operations.at(4).entered, 3u);
    EXPECT_EQ(r.seeds.at(44).dropped, 1u);
    ASSERT_EQ(r.losses.size(), 1u);
    EXPECT_EQ(r.losses[0].cause.witness.object.id, 12u);
    EXPECT_THROW((void)report(runs, {}, {.output = 0}), std::length_error);
}

TEST(Report, CountMultipleShapesOnceAndRefuseMixedPolicies) {
    Assessment a{{}, {}, {}, 1, 1, {}, {1, 2}};
    Outcome x{{{}, {8, 1}, 1, 1, 2, {}},
              {},
              {8, 2, ann::Action::drop, ann::Reason::visibility},
              1,
              true,
              0,
              0};
    a.rows.push_back(x);
    x.witness.shape = 2;
    x.stage = 2;
    a.rows.push_back(x);
    auto r = report({&a, 1});
    EXPECT_EQ(r.total.entered, 1u);
    EXPECT_EQ(r.losses[0].cause.stage, 2u);
    EXPECT_FALSE(report({}).total.survival());
    Assessment pair[]{a, a};
    ++pair[1].policy;
    EXPECT_THROW((void)report(pair), std::invalid_argument);
}

TEST(Report, CountStageExitsWithoutReenteringRemovedObjects) {
    Assessment a{{{}, 64, 64, img::Format::gray}, {}, {}, 1, 2, {}, {9, 1, 7}};
    for (size_t i = 0; i < 300; ++i) {
        Outcome row{{{}, {i, 1}, i, 1, 4, {}},
                    {},
                    {i, 4, ann::Action::drop, ann::Reason::visibility},
                    a.stages[i % 3],
                    false,
                    .2,
                    8};
        a.rows.push_back(row);
    }
    auto result = report({&a, 1});
    EXPECT_EQ(result.operations.at(9).entered, 300u);
    EXPECT_EQ(result.operations.at(1).entered, 200u);
    EXPECT_EQ(result.class_operations.at({4, 7}).entered, 100u);
    EXPECT_EQ(result.losses.size(), 300u);
    EXPECT_EQ(result.operations.at(7).survival(), 0.);
}

} // namespace didpix::apps::augmentor
