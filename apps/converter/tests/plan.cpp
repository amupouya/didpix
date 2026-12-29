#include <didpix/apps/converter/plan.hpp>
#include <gtest/gtest.h>
#include "fixture.hpp"

namespace didpix::apps::converter {

TEST(ConverterPlan, CountEveryAffectedObjectEvenWhenExamplesAreHidden) {
    Plan plan(test::prepare(), {}, true, 0);
    EXPECT_FALSE(plan.ready());
    EXPECT_TRUE(plan.report().examples.empty());
    EXPECT_EQ(plan.report().totals.objects, 1u);
    EXPECT_EQ(plan.report().totals.samples, 1u);
    EXPECT_EQ(plan.report().totals.decisions, 2u);
    EXPECT_EQ(plan.report().totals.recovered, 1u);
    EXPECT_EQ(plan.preview().findings().size(), 3u);
    EXPECT_THROW(plan.require(test::request()), std::logic_error);
}

TEST(ConverterPlan, DecisionsPinTheDestinationAndExactSubstitute) {
    auto preview = test::prepare();
    auto fields = preview.findings();
    Approval approval{test::request(), {fields[0]}};
    EXPECT_FALSE(Plan(preview, approval).ready());
    approval.fields.push_back(fields[1]);
    EXPECT_TRUE(Plan(preview, approval).ready());
    EXPECT_FALSE(Plan(preview, approval, false).ready());
    approval.fields[1].after = std::string("0 0 4 4");
    EXPECT_THROW((void)Plan(preview, approval), std::invalid_argument);
    approval.fields[1] = fields[1];
    approval.request.path = "different.txt";
    EXPECT_THROW((void)Plan(preview, approval), std::invalid_argument);
}

TEST(ConverterPlan, ChangedRevisionsAndUnresolvableClassesBlockDelivery) {
    auto request = test::request(14);
    Plan exact(test::prepare(14));
    EXPECT_TRUE(exact.ready());
    ++request.key.mapping.revision;
    EXPECT_THROW(exact.require(request), std::invalid_argument);
    auto missing = detect(test::source(), Mapping({3, 1}, {11}), test::request(14));
    Plan blocked(missing);
    EXPECT_GT(blocked.report().totals.blockers, 0u);
    EXPECT_THROW((void)Plan(missing, Approval{test::request(14), {missing.findings()[0]}}),
                 std::invalid_argument);
}
} // namespace didpix::apps::converter
