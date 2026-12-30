#include <didpix/apps/review/decision.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

namespace {

Finding finding() {
    return {9,
            {1, 2},
            {{1, 4}, 1},
            {5, 2},
            {7, 3},
            Issue::category,
            Box{{7, 3}, 1, {0, 0, 2, 2}},
            data::Version{6, 1},
            eval::Observation{4, 7, 1, 2},
            11};
}

ann::ReviewEvent action() {
    return {{7, 3}, 2, 3, ann::Role::reviewer, 8, ann::Verdict::correct, "wrong class", "wheel",
            11,     9, 6};
}

} // namespace

TEST(Decision, CorrectionKeepsPriorApprovalInHistoryOnly) {
    ann::Review original({7, 3});
    original.record({{7, 3}, 1, 1, ann::Role::annotator, 1, ann::Verdict::submit, "ready", ""});
    original.record({{7, 3}, 2, 2, ann::Role::reviewer, 2, ann::Verdict::approve, "ok", ""});
    Correction result{{1, 3}, {{1, 4}, 2}, {5, 3}, Box{{7, 4}, 2, {0, 0, 2, 2}}};
    Decision d(finding(), action(), result);
    auto next = d.history(original);
    EXPECT_TRUE(original.approved({7, 3}));
    EXPECT_EQ(next.stage(), ann::Stage::draft);
    EXPECT_EQ(next.target(), (ann::ObjectKey{7, 4}));
    EXPECT_EQ(next.events().size(), 3u);
    result.snapshot.revision = 2;
    EXPECT_THROW((void)Decision(finding(), action(), result), std::invalid_argument);
}

TEST(Decision, ModelAndAnchorAreEvidenceOnly) {
    auto e = action();
    EXPECT_THROW((void)Decision(finding(), e), std::invalid_argument);
    for (auto verdict : {ann::Verdict::confirm, ann::Verdict::reject, ann::Verdict::defer}) {
        e.verdict = verdict;
        Decision d(finding(), e);
        EXPECT_EQ(d.history(ann::Review({7, 3})).stage(), ann::Stage::draft);
    }
    e.model.reset();
    EXPECT_THROW((void)Decision(finding(), e), std::invalid_argument);
}

TEST(Decision, InvalidOverlapPolicyCannotBeRecorded) {
    auto f = finding();
    f.thresholds = Thresholds{.agree = .2, .associate = .3};
    auto event = action();
    event.verdict = ann::Verdict::reject;
    EXPECT_THROW((void)Decision(f, event), std::invalid_argument);
}

} // namespace didpix::apps::review
