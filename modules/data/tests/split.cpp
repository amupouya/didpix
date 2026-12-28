#include <didpix/data/split.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::data {

TEST(Split, ExhaustiveSmallAssignmentsAgainstIndependentRule) {
    Ref a{{7, 11}, 2}, b{{7, 12}, 1}, c{{7, 21}, 1};
    Partition parts[]{{0}, {1, true}};
    Membership f[]{{{}, a, 1}, {{}, b, 2}};
    Relation hard[]{Relation::video};
    for (unsigned mask = 0; mask < 8; ++mask) {
        Assignment rows[]{
            {a, 0, mask & 1u}, {b, 0, (mask >> 1) & 1u}, {c, 1, (mask >> 2) & 1u, true}};
        Split plan(rows, f, nullptr, {parts, hard});
        EXPECT_EQ(plan.report().valid(), mask == 4u);
        EXPECT_TRUE(plan.eligible(b, 0));
        EXPECT_FALSE(plan.eligible(b, 1));
    }
}

TEST(Split, DerivedCropCannotJoinOrEscapeClosedHoldout) {
    Ref a{{1, 21}, 2}, b{{1, 22}, 1};
    Node nodes[]{{a, Origin::original}, {b, Origin::derived, Version{3, 1}}};
    Edge edges[]{{b, a, 0, 0}};
    Lineage g(nodes, edges);
    Partition parts[]{{0}, {1, true}};
    Relation hard[]{Relation::ancestry};
    Assignment rows[]{{a, 1, 1, true}, {b, {}, {}}};
    Split plan(rows, {}, &g, {parts, hard});
    EXPECT_FALSE(plan.report().valid());
    EXPECT_FALSE(plan.eligible(b, 0));
    EXPECT_FALSE(plan.eligible(b, 1));
    EXPECT_TRUE(plan.components().path(a, b));
    Split unknown(rows, {}, nullptr, {parts, hard});
    EXPECT_FALSE(unknown.report().complete);
}

TEST(Split, ChronologySupportAndOutputCaps) {
    Ref a{{1, 1}, 0}, b{{1, 2}, 0};
    Partition p[]{{0, false, 2, 0}, {1, false, 2, 1}};
    Assignment rows[]{{a, 0, 0, false, false, Window{-5, 0}, 0},
                      {b, 1, 1, false, false, Window{0, 8}, 0}};
    Support support[]{{b, 5, 7}, {b, 5, 3}};
    Quota quotas[]{{1, 5, 10, 10}};
    Rules rules{p, {}, {}, support, quotas, true};
    Split s(rows, {}, nullptr, rules);
    EXPECT_TRUE(s.report().valid());
    EXPECT_EQ(s.report().totals[0].count, 10u);
    rules.gap = 1;
    Split blocked(rows, {}, nullptr, rules, {.output = 0});
    EXPECT_FALSE(blocked.report().valid());
    EXPECT_TRUE(blocked.report().issues.empty());
    rows[1].timebase = 1;
    Split missing(rows, {}, nullptr, rules);
    EXPECT_FALSE(missing.report().complete);
    support[0].count = UINT64_MAX;
    EXPECT_THROW((void)Split(rows, {}, nullptr, rules), std::overflow_error);
}

TEST(Split, NewSweepAndCropHaveIndependentLocksAndWitnesses) {
    Ref a{{1, 11}, 0}, b{{1, 12}, 0}, fresh{{1, 13}, 0}, test{{1, 21}, 0}, crop{{1, 22}, 0};
    Node nodes[]{{a, Origin::original},
                 {b, Origin::original},
                 {fresh, Origin::original},
                 {test, Origin::original},
                 {crop, Origin::derived, Version{4, 1}}};
    Edge parent{crop, test, 0, 0};
    Lineage graph(nodes, {&parent, 1});
    Partition parts[]{{0}, {1, true}};
    Relation hard[]{Relation::ancestry, Relation::drive, Relation::duplicate};
    Group g{Relation::drive, 0, 3};
    Membership links[]{{g, a, 1},
                       {g, b, 2},
                       {g, fresh, 3},
                       {{Relation::duplicate, 0, 1}, b, 4},
                       {{Relation::duplicate, 0, 1}, test, 5}};
    Assignment rows[]{
        {a, 0, 0, true}, {b, 0, 0}, {fresh, {}, 0}, {test, 1, 1, true}, {crop, {}, {}}};
    Split units(rows, {links, 3}, &graph, {parts, hard});
    EXPECT_TRUE(units.eligible(fresh, 0));
    EXPECT_FALSE(units.eligible(fresh, 1));
    EXPECT_FALSE(units.eligible(crop, 0));
    EXPECT_FALSE(units.eligible(crop, 1));
    Split merged(rows, links, &graph, {parts, hard});
    EXPECT_FALSE(merged.report().valid());
    EXPECT_FALSE(merged.eligible(fresh, 0));
    EXPECT_TRUE(merged.components().path(b, test));
}

TEST(Split, WitnessLimitKeepsEarlierViolationsAndChecksLaterEvidence) {
    const Ref a{{1, 1}, 0}, b{{1, 2}, 0};
    const Partition parts[]{{0, false, 1, 0}, {1, false, 1, 1}};
    const Assignment rows[]{{b, 0, 0}, {a, 0, 0, false, false, Window{2, 4}, 0}};
    const Quota quotas[]{{1, 42, 1, 2}};
    const Rules rules{parts, {}, {}, {}, quotas, true};

    // In key order b exceeds capacity. The empty partition then misses its quota
    // and b has no time evidence, even when only one witness can be retained.
    Split split(rows, {}, nullptr, rules, {.output = 1});
    const auto &report = split.report();
    EXPECT_FALSE(report.complete);
    EXPECT_EQ(report.violations, 3u);
    ASSERT_EQ(report.issues.size(), 1u);
    EXPECT_EQ(report.issues.front().kind, Violation::capacity);
    EXPECT_EQ(report.issues.front().member, b);
}

TEST(Split, ChronologyUsesLatestEndAcrossAllEarlierPartitions) {
    const Ref a{{1, 1}, 0}, b{{1, 2}, 0}, c{{1, 3}, 0};
    const Partition parts[]{{0, false, 2, 0}, {1, false, 1, 1}};
    Assignment rows[]{{a, 0, 0, false, false, Window{0, 20}, 3},
                      {b, 0, 0, false, false, Window{5, 6}, 3},
                      {c, 1, 1, false, false, Window{21, 25}, 3}};
    const Rules rules{parts, {}, {}, {}, {}, true, 2};
    Split plan(rows, {}, nullptr, rules);
    ASSERT_EQ(plan.report().issues.size(), 1u);
    const auto &issue = plan.report().issues.front();
    EXPECT_EQ(issue.kind, Violation::chronology);
    EXPECT_EQ(issue.member, c);
    EXPECT_EQ(issue.witness, a);
    rows[2].interval->begin = 22;
    Split boundary(rows, {}, nullptr, rules);
    EXPECT_TRUE(boundary.report().valid());
}

} // namespace didpix::data
