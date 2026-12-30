#include <didpix/apps/review/audit.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

namespace {

Queue selection() {
    Sample rows[]{{{{1, 1}, 2}, 3, 4, Partition::train, true},
                  {{{1, 2}, 1}, 3, 4, Partition::train, true},
                  {{{1, 3}, 1}, 3, 4, Partition::test, true}};
    return choose(Scope({1, 7}, rows), {4, 5, {2}});
}

Decision disposition(data::Ref ref, data::Id id, ann::Verdict verdict) {
    Finding f{id,
              {1, 7},
              ref,
              {4, 2},
              {6, 3},
              Issue::category,
              Box{{6, 3}, 5, {0, 0, 2, 2}},
              data::Version{8, 4},
              eval::Observation{ref.key.id, 6, 5, 9}};
    ann::ReviewEvent event{{6, 3}, 1,  2, ann::Role::reviewer, 3, verdict, "mismatch", "comment",
                           {},     id, 8};
    std::optional<Correction> result;
    if (verdict == ann::Verdict::correct) {
        result =
            Correction{{1, 8}, {ref.key, ref.revision + 1}, {4, 3}, Box{{6, 4}, 9, {0, 0, 2, 2}}};
    }
    return Decision(f, event, result);
}

} // namespace

TEST(Audit, TraceOriginalCellThroughCorrectionAndPreserveOmissions) {
    auto q = selection();
    auto ref = q.items[1].sample.ref;
    Audit report(
        q, {{ref,
             4000,
             {disposition(ref, 1, ann::Verdict::correct), disposition(ref, 2, ann::Verdict::reject),
              disposition(ref, 3, ann::Verdict::defer)}}});
    auto trail = report.trace(5, 9);
    ASSERT_EQ(trail.size(), 3u);
    EXPECT_EQ(report.decision(trail[0]).result()->snapshot.revision, 8u);
    EXPECT_EQ(report.decision(trail[0]).event().comment, "comment");
    EXPECT_EQ(report.manifest().rejected.size(), 1u);
    EXPECT_EQ(report.manifest().deferred.size(), 1u);
    EXPECT_EQ(report.manifest().pending, (std::vector<size_t>{0}));
    EXPECT_EQ(report.queue().excluded.size(), 1u);
    EXPECT_TRUE(report.trace(5, {}).empty());
}

TEST(Audit, RejectDuplicateOrForeignVisitsAndFindingIds) {
    auto q = selection();
    auto ref = q.items[0].sample.ref;
    Visit v{ref, 10};
    EXPECT_THROW((void)Audit(q, {v, v}), std::invalid_argument);
    auto d = disposition(ref, 1, ann::Verdict::confirm);
    EXPECT_THROW((void)Audit(q, {{ref, 10, {d, d}}}), std::invalid_argument);
    EXPECT_THROW((void)Audit(q, {{q.items[1].sample.ref, 10, {d}}}), std::invalid_argument);
}

TEST(Audit, RejectModifiedEligibilityAndInflatedBudget) {
    auto q = selection();
    q.items[0].sample.approved = true;
    EXPECT_THROW((void)Audit(q, {}), std::invalid_argument);
    q.items[0].sample.approved = false;
    q.config.budget.count = 1;
    EXPECT_THROW((void)Audit(q, {}), std::invalid_argument);
}

} // namespace didpix::apps::review
