#include <didpix/apps/doctor/repair.hpp>
#include <didpix/apps/doctor/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::doctor {

TEST(Repair, PartialClipNeverMutatesAndTouchingNeedsReview) {
    data::Ref sample{{1, 4}, 3};
    Box rows[]{{{2, {9, 1}}, 4, 7, {-2, 1, 6, 5}}, {{2, {8, 1}}, 5, 7, {10, 0, 12, 2}}};
    geo::XYXY window{0, 0, 10, 10};
    Report report({1, 3});
    boxes(report, sample, rows, window);
    auto plan = preview(report, 0, sample, rows[0], window);
    ASSERT_TRUE(plan);
    EXPECT_EQ(plan->after, (geo::XYXY{0, 1, 6, 5}));
    EXPECT_DOUBLE_EQ(plan->retained, 0.75);
    EXPECT_EQ(rows[0].value.x1, -2.);
    EXPECT_FALSE(preview(report, 1, sample, rows[1], window));
    EXPECT_THROW((void)preview(report, 0, {{1, 4}, 4}, rows[0], window), std::invalid_argument);
    rows[0].focus.object.version++;
    EXPECT_THROW((void)preview(report, 0, sample, rows[0], window), std::invalid_argument);
}

TEST(Repair, OnlyIdenticalAssignmentsCanBeCollapsed) {
    data::Document doc{{4, 1}, 2};
    data::Label labels_in[]{
        {{4, {10, 2}}, 7}, {{4, {11, 1}}, 7}, {{4, {10, 2}}, 7}, {{4, {11, 1}}, 7, true}};
    data::Sample row{
        .ref = {{1, 1}, 1}, .documents = {&doc, 1}, .labels = labels_in, .labels_complete = true};
    Report report({1, 2});
    data::Snapshot s({{1, 2}}, {&row, 1});
    labels(report, s, ann::Schema(2, {{7, "fox"}}));
    auto proposals = repetitions(report, s.at(0));
    ASSERT_EQ(proposals.size(), 1u);
    EXPECT_EQ(proposals[0].keep, 0u);
    EXPECT_EQ(proposals[0].remove, 2u);
    EXPECT_EQ(s.at(0).labels.size(), 4u);
}

TEST(Repair, QueueKeepsBothEndpointsAndUnboundEvidence) {
    Report r({1, 1});
    r.begin(Check::leaks, 2);
    data::Ref a{{1, 1}, 1}, b{{1, 2}, 1};
    r.add(Rule::split_leak, {b, 1, 2, {}, a});
    r.add(Rule::uncertain_link, {a});
    r.add(Rule::split_constraint, {{}, 7});
    auto queue = review(r);
    EXPECT_TRUE(queue.complete);
    ASSERT_EQ(queue.samples.items().size(), 2u);
    EXPECT_EQ(queue.samples.items()[0].sample, b);
    EXPECT_EQ(queue.samples.items()[1].sample, a);
    EXPECT_EQ(queue.unbound, (std::vector<std::size_t>{2}));
}
} // namespace didpix::apps::doctor
