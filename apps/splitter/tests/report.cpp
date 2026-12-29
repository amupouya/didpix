#include <didpix/apps/splitter/report.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterReport, DistinguishCandidateOverlapFromConfirmedLeakage) {
    data::Ref a{{7, 1}, 2}, b{{7, 2}, 1}, c{{7, 3}, 1};
    data::Assignment rows[] = {{a, 0}, {b, 1}, {c, {}, {}, false, true}};
    data::Partition parts[] = {{0}, {1, true}};
    Weight shares[] = {{0, 4}, {1, 1}};
    data::Support support[] = {{a, 91, 3}, {b, 91, 1}, {c, 91, 10}};
    data::Group duplicate{data::Relation::duplicate, 1, 1}, subject{data::Relation::subject, 1, 1};
    data::Membership facts[] = {
        {duplicate, a, 12}, {duplicate, b, 14, true, 0.8}, {subject, a, 4}, {subject, b, 5}};
    Request request{rows, shares, {parts, {}, {}, support}, facts};
    auto valid = allocate(request, {.similarity = 0.9});
    auto summary = report(valid);
    EXPECT_EQ(summary.status, Status::approximate);
    EXPECT_EQ(summary.eligible, 2u);
    EXPECT_EQ(summary.excluded, 1u);
    EXPECT_EQ(summary.overlaps, 2u);
    EXPECT_EQ(summary.confirmed, 1u);
    EXPECT_EQ(summary.hard, 0u);
    EXPECT_EQ(summary.partitions.at(0).target.count, 2u);
    EXPECT_DOUBLE_EQ(summary.partitions.at(0).actual, 0.5);
    EXPECT_DOUBLE_EQ(summary.classes.at(0).actual, 0.75);
    EXPECT_EQ(summary.classes.at(1).total, 4u);
    auto blocked = allocate(request, {.similarity = 0.8});
    auto preview = report(blocked);
    EXPECT_EQ(preview.hard, 1u);
    EXPECT_EQ(preview.blocked, 1u);
    ASSERT_EQ(preview.examples.size(), 2u);
    EXPECT_EQ(preview.examples.back().first_evidence, 12u);
    EXPECT_EQ(preview.examples.back().second_evidence, 14u);
    EXPECT_EQ(report(blocked, 0).overlaps, 2u);
    EXPECT_TRUE(report(blocked, 0).examples.empty());
}

TEST(SplitterReport, IncompleteHoldoutNeverLooksLikeFullCoverage) {
    data::Assignment rows[] = {{{{1, 1}, 1}, 0}, {{{1, 2}, 1}}};
    data::Partition parts[] = {{0, true}};
    Weight weights[] = {{0, 1}};
    auto failed = allocate({rows, weights, {parts}});
    auto summary = report(failed);
    EXPECT_EQ(summary.unassigned, 1u);
    EXPECT_EQ(summary.partitions.at(0).actual, 0.5);
    EXPECT_EQ(summary.status, Status::infeasible);
    EXPECT_THROW((void)report(failed, 1, {.bytes = 1}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)report(failed, 1, {.stop = stop.get_token()}), data::Cancelled);
}

TEST(SplitterReport, ConflictingExclusionDoesNotRemoveLockedMembersEvenInPreview) {
    data::Assignment rows[] = {{{{7, 1}, 2}, 0, {}, true, true}, {{{7, 2}, 1}, 1, {}, false, true}};
    data::Partition parts[] = {{0}, {1, true}};
    Weight shares[] = {{0, 1}, {1, 1}};
    auto result = allocate({rows, shares, {parts}}, {.preserve = false});
    EXPECT_EQ(result.status, Status::infeasible);
    EXPECT_EQ(result.rows[0].assigned, 0u);
    EXPECT_EQ(result.rows[1].assigned, 1u);
    EXPECT_EQ(report(result).changed, 0u);
    EXPECT_EQ(report(result).excluded, 0u);
    EXPECT_EQ(result.check.report().violations, 2u);
}
} // namespace didpix::apps::splitter
