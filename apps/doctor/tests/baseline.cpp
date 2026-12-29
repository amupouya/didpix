#include <didpix/apps/doctor/baseline.hpp>
#include <didpix/apps/doctor/shapes.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::doctor {

TEST(Baseline, OnlyNewBoxFailsAcrossRevisions) {
    Report a({1, 1}), b({1, 2});
    Box rows[]{{{2, {9, 1}}, 4, 3, {-1, 0, 1, 1}}, {{2, {7, 1}}, 8, 3, {0, 0, 3, 1}}};
    boxes(a, {{1, 8}, 1}, {rows, 1}, {0, 0, 2, 2});
    rows[0].focus.object.version++;
    boxes(b, {{1, 8}, 2}, rows, {0, 0, 2, 2});
    auto diff = compare(a, b);
    ASSERT_EQ(diff.rows.size(), 2u);
    EXPECT_EQ(diff.rows[0].state, Change::known);
    EXPECT_EQ(diff.rows[1].state, Change::added);
    EXPECT_EQ(diff.regressions, 1u);
    EXPECT_FALSE(diff.passed());
    EXPECT_TRUE(compare(b, b).passed());
}

TEST(Baseline, MultiplicityAndTruncationAreExplicit) {
    Report a({1, 1}), b({1, 2}, {}, {.output = 1});
    a.begin(Check::files, 2);
    b.begin(Check::files, 2);
    for (auto report : {&a, &b}) {
        report->add(Rule::corrupt, {data::Ref{{1, 7}, 1}});
        report->add(Rule::corrupt, {data::Ref{{1, 7}, 1}});
    }
    auto diff = compare(a, b);
    EXPECT_FALSE(diff.passed());
    EXPECT_EQ(diff.rows.at(1).state, Change::unknown);
    EXPECT_EQ(compare(b, a).regressions, 0u);
}

TEST(Baseline, NeverCompareDifferentScopesPoliciesOrChecks) {
    Report a({1, 1}), b({1, 2}, {}, {}, {8, 1}), c({1, 2}, Policy{{1, 3}}), d({1, 2});
    a.begin(Check::files, 1);
    b.begin(Check::files, 1);
    c.begin(Check::files, 1);
    d.begin(Check::format, 1);
    EXPECT_THROW((void)compare(a, b), std::invalid_argument);
    EXPECT_THROW((void)compare(a, c), std::invalid_argument);
    EXPECT_THROW((void)compare(a, d), std::invalid_argument);
}

TEST(Baseline, InterruptedCheckCannotClearExistingIssue) {
    Report r({1, 1}, {}, {.bytes = 0});
    Box b{{1, {3, 1}}, 1, 4, {-1, 0, 1, 1}};
    EXPECT_THROW(boxes(r, {{1, 1}, 2}, {&b, 1}, {0, 0, 2, 2}), std::length_error);
    EXPECT_FALSE(r.clean());
    EXPECT_FALSE(r.complete());
}

} // namespace didpix::apps::doctor
