#include <didpix/apps/doctor/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::doctor {

TEST(Labels, MissingBlankAndConfirmedNegativeAreDistinct) {
    data::Document doc{{4, 1}, 2};
    data::Coverage empty{4, ann::LabelFile::empty, ann::Examination::unseen},
        negative{4, ann::LabelFile::empty, ann::Examination::negative};
    data::Sample rows[]{{{{1, 1}, 1}},
                        {.ref = {{1, 2}, 1},
                         .documents = {&doc, 1},
                         .coverage = {&empty, 1},
                         .labels_complete = true},
                        {.ref = {{1, 3}, 1},
                         .documents = {&doc, 1},
                         .coverage = {&negative, 1},
                         .labels_complete = true}};
    Report r({1, 3});
    labels(r, data::Snapshot({{1, 3}}, rows, 1), ann::Schema(2, {{7, "fox"}}));
    ASSERT_EQ(r.total(), 2u);
    EXPECT_EQ(r.findings()[0].rule, Rule::missing_label);
    EXPECT_EQ(r.findings()[1].rule, Rule::unknown_coverage);
    EXPECT_EQ(r.findings()[1].where.sample->key.id, 2u);
}

TEST(Labels, UnsortedRepeatedAndForeignClassesKeepObjectIdentity) {
    data::Document doc{{4, 1}, 2};
    data::Coverage seen{4, ann::LabelFile::present, ann::Examination::complete};
    data::Label values[]{{{4, {10, 2}}, 7}, {{4, {11, 1}}, 99}, {{4, {10, 2}}, 7}};
    data::Sample row{.ref = {{1, 1}, 1},
                     .documents = {&doc, 1},
                     .labels = values,
                     .coverage = {&seen, 1},
                     .labels_complete = true};
    Report r({1, 3});
    data::Snapshot s({{1, 3}}, {&row, 1});
    labels(r, s, ann::Schema(2, {{7, "fox"}, {8, "otter"}}, {1, 2}));
    ASSERT_EQ(r.total(), 2u);
    EXPECT_EQ(r.findings()[0].rule, Rule::duplicate_label);
    EXPECT_EQ(r.findings()[0].where.object->object.id, 10u);
    EXPECT_EQ(r.findings()[1].rule, Rule::unknown_class);
    EXPECT_EQ(r.findings()[1].where.detail, 99u);
    Report stale({1, 3});
    labels(stale, s, ann::Schema(3, {{9, "car"}}));
    ASSERT_EQ(stale.total(), 1u);
    EXPECT_EQ(stale.findings()[0].rule, Rule::stale_schema);
}

TEST(Labels, OnlyIntersectingPositiveContradictsScopedNegative) {
    ann::Schema schema(1, {{7, "fox"}});
    ann::Coverage scope{{2, {7}, 3}, ann::Examination::negative, ann::LabelFile::present};
    ann::Fact fact{2, 7, 9, ann::Intersection::none};
    Report r({1, 1});
    coverage(r, {{1, 2}, 4}, 4, scope, schema, {&fact, 1}, true);
    EXPECT_TRUE(r.clean());
    fact.overlap = ann::Intersection::yes;
    coverage(r, {{1, 2}, 4}, 4, scope, schema, {&fact, 1}, true);
    ASSERT_EQ(r.total(), 1u);
    EXPECT_EQ(r.findings()[0].rule, Rule::negative_conflict);
    EXPECT_EQ(r.findings()[0].where.detail, 9u);
}

TEST(Labels, SeparateDocumentsDoNotShareNegativeEvidence) {
    data::Document docs[]{{{7, 1}, 2}, {{3, 1}, 2}, {{9, 1}, 2, ann::Layer::suggestion}};
    data::Label values[]{{{3, {4, 1}}, 7, true}, {{9, {5, 1}}, 99}, {{7, {6, 1}}, 7}};
    data::Coverage states[]{{3, ann::LabelFile::present, ann::Examination::negative},
                            {7, ann::LabelFile::present, ann::Examination::negative}};
    data::Sample row{.ref = {{1, 1}, 1},
                     .documents = docs,
                     .labels = values,
                     .coverage = states,
                     .labels_complete = true};
    Report report({1, 1});
    labels(report, data::Snapshot({{1, 1}}, {&row, 1}), ann::Schema(2, {{7, "fox"}}));
    ASSERT_EQ(report.total(), 2u);
    EXPECT_EQ(report.findings()[0].rule, Rule::unknown_coverage);
    EXPECT_EQ(report.findings()[0].where.subject, 3u);
    EXPECT_EQ(report.findings()[1].rule, Rule::negative_conflict);
    EXPECT_EQ(report.findings()[1].where.subject, 7u);
}

} // namespace didpix::apps::doctor
