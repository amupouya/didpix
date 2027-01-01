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

TEST(ConverterPlan, AuthoredBoxRequiresAnExplicitRegionOmission) {
    constexpr auto text = R"({"images":[{"id":13,"file_name":"a.jpg","width":4,"height":4}],
        "categories":[{"id":91,"name":"part"}],"annotations":[
        {"id":442619,"image_id":13,"category_id":91,"bbox":[1,0,3,4],
        "segmentation":[[0,0,1,0,1,0,0,1]]}]})";
    const auto src = test::source(text);
    auto map = test::mapping();
    auto request = test::request();
    try {
        (void)detect(src, map, request);
        FAIL();
    } catch (const fmt::coco::Invalid &e) {
        EXPECT_EQ(e.entity, 442619u);
        EXPECT_EQ(e.offset, std::string_view(text).find(R"({"id":442619)"));
        EXPECT_EQ(e.fault, fmt::coco::Fault::shape);
    }
    auto preview = detect(src, map, request, {.bounds = Bounds::authored});
    EXPECT_EQ(preview.boxes()[0], (geo::XYXY{1, 0, 4, 4}));
    ASSERT_EQ(preview.findings().size(), 2u);
    const auto &loss = preview.findings()[0];
    EXPECT_EQ(loss.field.path, "polygon");
    EXPECT_EQ(loss.change, fmt::Change::omitted);
    EXPECT_EQ(loss.field.subject.object->id, 442619u);
    EXPECT_FALSE(Plan(preview).ready());
    EXPECT_TRUE(Plan(preview, Approval{request, {loss}}).ready());
    auto mask = detect(test::source(), map, request, {.bounds = Bounds::authored});
    EXPECT_EQ(mask.boxes()[0], (geo::XYXY{0, 0, 4, 4}));
    EXPECT_EQ(mask.findings()[0].field.path, "mask");
    EXPECT_THROW((void)Plan(mask, Approval{request, {loss}}), std::invalid_argument);
}

} // namespace didpix::apps::converter
