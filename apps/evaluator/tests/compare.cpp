#include <didpix/apps/evaluator/compare.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

namespace {

data::Ref sample{{1, 7}, 2};
Object box{sample, 1, 7, geo::XYXY{0, 0, 2, 2}};

Evidence saved(bool drop = false) {
    Predictions p{{2, 1}, {sample}, {{box, .8}}};
    if (drop) {
        p.rows.clear();
    }
    auto wrong = box;
    wrong.label = 8;
    Labels l{{3, 1}, {sample}, {{wrong}}};
    return {Roster({1, 1}, eval::Split::test, {{sample, 4, 9}}), {{4, 2}, {7, 8}}, p, l};
}

} // namespace

TEST(Compare, AttributeLabelCorrectionThenModelRegression) {
    Detection a(saved());
    Detection b(a.evidence().relabel({{3, 2}, {sample}, {{box}}}));
    Detection c(b.evidence().repredict({{2, 2}, {sample}, {}}));
    auto labels = compare(a, b), model = compare(b, c);
    EXPECT_EQ(labels.axis, eval::Change::labels);
    EXPECT_EQ(labels.fixed, (data::Version{2, 1}));
    EXPECT_EQ(labels.old_rates.recall.value, 0);
    EXPECT_EQ(labels.new_rates.recall.value, 1);
    EXPECT_EQ(labels.differences.at(0).old_errors.size(), 2u);
    EXPECT_EQ(model.axis, eval::Change::model);
    EXPECT_EQ(model.fixed, (data::Version{3, 2}));
    EXPECT_EQ(model.new_rates.recall.value, 0);
    EXPECT_EQ(model.sources.at(0), sample);
    auto i = model.differences.at(0).new_errors.at(0);
    EXPECT_EQ(c.matches().events.at(i).reference->key.object, 1u);
    EXPECT_THROW((void)compare(a, c), std::invalid_argument);
}

TEST(Compare, IdenticalModelTokenCannotHideRemovedPrediction) {
    Detection a(saved());
    Detection changed(saved(true).relabel({{3, 2}, {sample}, {{box}}}));
    EXPECT_THROW((void)compare(a, changed), std::invalid_argument);
    EXPECT_THROW((void)compare(a, a), std::invalid_argument);
}

} // namespace didpix::apps::evaluator
