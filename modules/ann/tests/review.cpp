#include <didpix/ann/review.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::ann {

TEST(Review, ApprovalIsRevisionSpecificAndRetainsAudit) {
    Review r({5, 7});
    ReviewEvent e{{5, 7}, 1, 2, Role::annotator, 3, Verdict::submit, "ready", ""};
    r.record(e);
    e.verdict = Verdict::approve;
    EXPECT_THROW(r.record(e), std::invalid_argument);
    e.role = Role::reviewer;
    e.author = 3;
    r.record(e);
    EXPECT_TRUE(r.approved({5, 7}));
    r.revise({5, 8});
    EXPECT_EQ(r.stage(), Stage::draft);
    EXPECT_FALSE(r.approved({5, 8}));
    EXPECT_THROW(r.record(e), std::invalid_argument);
    EXPECT_EQ(r.events().size(), 2u);
    EXPECT_EQ(r.events()[1].target.version, 7u);
}

TEST(Review, FindingDecisionNeverApproves) {
    Review r({1, 1});
    ReviewEvent e{{1, 1}, 2, 3, Role::reviewer, 4, Verdict::confirm, "wrong class", "see wheel",
                  7,      8, 9};
    r.record(e);
    EXPECT_EQ(r.stage(), Stage::draft);
    e.verdict = Verdict::submit;
    r.record(e);
    e.verdict = Verdict::return_issue;
    r.record(e);
    EXPECT_EQ(r.stage(), Stage::returned);
    EXPECT_EQ(r.events().back().anchor, 7u);
}

TEST(Review, IndependentPassesRetainMinorityAndReference) {
    Opinion passes[]{{{1, 2}, 1, 11, 3, 8}, {{1, 2}, 2, 12, 4, 9}, {{1, 2}, 3, 13, 3, 10}};
    const auto tie = compare(std::span(passes).first(2), passes[2]);
    EXPECT_TRUE(tie.tied);
    EXPECT_FALSE(tie.agrees_with_reference.has_value());
    const auto result = compare(passes, Opinion{{1, 2}, 4, 14, 4, 11});
    EXPECT_TRUE(result.conflict);
    EXPECT_EQ(result.votes.front().count, 2u);
    EXPECT_EQ(result.agrees_with_reference, false);
    ReviewEvent e{{1, 2}, 5, 8, Role::adjudicator, 0, Verdict::adjudicate, "geometry", "", {}, 9};
    const auto decision = adjudicate(passes, e, 2);
    EXPECT_EQ(decision.originals[1].label, 4u);
    EXPECT_EQ(decision.originals.size(), 3u);
    EXPECT_THROW((void)adjudicate(passes, e, 6), std::invalid_argument);
    passes[2].pass = 1;
    EXPECT_THROW((void)compare(passes), std::invalid_argument);
}

} // namespace didpix::ann
