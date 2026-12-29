#include <didpix/apps/splitter/allocate.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>

namespace didpix::apps::splitter {

TEST(SplitterAllocate, SeededRandomIsStableAcrossInputOrders) {
    std::vector<data::Assignment> rows;
    for (size_t i = 0; i < 1000; ++i) {
        rows.push_back({{{8, i}, 1}});
    }
    data::Partition parts[] = {{7}, {3}, {9}};
    Weight shares[] = {{7, 8}, {3, 1}, {9, 1}};
    Request request{rows, shares, {parts}};
    auto a = allocate(request, {.seed = 42});
    ASSERT_EQ(a.status, Status::matched);
    EXPECT_EQ(a.check.report().counts[1].assigned, 800u);
    EXPECT_EQ(a.check.report().counts[2].assigned, 100u);
    std::ranges::reverse(rows);
    std::ranges::reverse(parts);
    std::ranges::reverse(shares);
    EXPECT_EQ(allocate(request, {.seed = 42}).rows, a.rows);
    EXPECT_NE(allocate(request, {.seed = 43}).rows, a.rows);
}

TEST(SplitterAllocate, StratifyLabelsAndEnforcePerPartitionMinima) {
    std::vector<data::Assignment> rows;
    std::vector<data::Support> labels;
    for (size_t i = 0; i < 12; ++i) {
        rows.push_back({{{1, i}, 1}});
        labels.push_back({rows.back().member, i < 4 ? 91u : 13u, 1});
    }
    data::Partition parts[] = {{0}, {1}};
    Weight shares[] = {{0, 1}, {1, 1}};
    data::Quota quotas[] = {{0, 91, 2, 2}, {1, 91, 2, 2}};
    Request request{rows, shares, {parts, {}, {}, labels, quotas}};
    auto result = allocate(request, {.seed = 7, .stratified = true});
    ASSERT_TRUE(result.valid());
    ASSERT_EQ(result.check.report().totals.size(), 4u);
    for (auto t : result.check.report().totals) {
        EXPECT_EQ(t.count, t.label == 91 ? 2u : 4u);
    }
    quotas[0].minimum = quotas[0].maximum = 3;
    auto unresolved = allocate(request, {.retries = 0});
    EXPECT_EQ(unresolved.status, Status::exhausted);
    EXPECT_FALSE(unresolved.valid());
    auto impossible = allocate(request, {.retries = 20000});
    EXPECT_EQ(impossible.status, Status::infeasible);
    EXPECT_FALSE(impossible.limited);
}

TEST(SplitterAllocate, NewSweepFollowsDriveAndDuplicateConflictPreservesHoldout) {
    data::Ref a{{2, 0}, 1}, b{{2, 1}, 2}, c{{2, 2}, 1};
    data::Assignment rows[] = {{a, 0}, {b}, {c, 1}};
    data::Partition parts[] = {{0}, {1, true}};
    Weight shares[] = {{0, 1}, {1, 1}};
    data::Relation hard[] = {data::Relation::drive};
    data::Group drive{data::Relation::drive, 4, 0}, dupe{data::Relation::duplicate, 4, 1};
    data::Membership facts[] = {
        {drive, a, 1}, {drive, b, 2}, {dupe, b, 3, true, 0.9}, {dupe, c, 4, true, 0.9}};
    Request request{rows, shares, {parts, hard}, facts};
    auto ok = allocate(request, {.similarity = 0.95});
    ASSERT_TRUE(ok.valid());
    EXPECT_EQ(ok.rows[1].assigned, 0u);
    EXPECT_EQ(ok.check.report().changed, (std::vector<data::Ref>{b}));
    auto conflict = allocate(request, {.similarity = 0.9});
    EXPECT_EQ(conflict.status, Status::infeasible);
    EXPECT_FALSE(conflict.rows[1].assigned);
    EXPECT_EQ(conflict.rows[2].assigned, 1u);
    ASSERT_TRUE(conflict.check.components().path(a, c));
    EXPECT_EQ(conflict.check.components().path(a, c)->size(), 2u);
}

TEST(SplitterAllocate, ClosedHoldoutRejectsCropAndUnknownOriginsAreIncomplete) {
    data::Ref a{{1, 0}, 2}, b{{1, 1}, 1};
    data::Node nodes[] = {{a, data::Origin::original},
                          {b, data::Origin::derived, data::Version{1, 1}}};
    data::Edge edge{b, a, 0, 0};
    data::Lineage graph(nodes, {&edge, 1});
    data::Assignment rows[] = {{a, 1}, {b}};
    data::Partition parts[] = {{0}, {1, true}};
    Weight shares[] = {{0, 1}, {1, 1}};
    data::Relation hard[] = {data::Relation::ancestry};
    Request request{rows, shares, {parts, hard}};
    EXPECT_EQ(allocate(request).status, Status::incomplete);
    request.lineage = &graph;
    auto result = allocate(request);
    EXPECT_EQ(result.status, Status::infeasible);
    EXPECT_FALSE(result.rows[1].assigned);
    EXPECT_TRUE(result.check.components().path(a, b));
}

TEST(SplitterAllocate, TemporalSplitUsesRanksAndNeverInventsMissingTime) {
    data::Assignment rows[] = {{{{1, 0}, 0}, {}, {}, false, false, data::Window{10, 12}, 1},
                               {{{1, 1}, 0}, {}, {}, false, false, data::Window{2, 5}, 1},
                               {{{1, 2}, 0}, {}, {}, false, false, data::Window{0, 2}, 1}};
    data::Partition parts[] = {{0, false, 3, 2}, {9, false, 3, 1}};
    Weight shares[] = {{0, 1}, {9, 2}};
    Request request{rows, shares, {parts, {}, {}, {}, {}, true, 5}};
    auto result = allocate(request);
    ASSERT_TRUE(result.valid());
    EXPECT_EQ(result.rows[0].assigned, 0u);
    EXPECT_EQ(result.rows[1].assigned, 9u);
    EXPECT_EQ(result.rows[2].assigned, 9u);
    request.rules.gap = 6;
    EXPECT_EQ(allocate(request).status, Status::approximate);
    rows[0].interval.reset();
    auto unresolved = allocate(request);
    EXPECT_EQ(unresolved.status, Status::incomplete);
    EXPECT_EQ(unresolved.unknown_time, rows[0].member);
}

TEST(SplitterAllocate, ExcludedLeaderStillAllowsActiveMembersAndEmptySelections) {
    data::Assignment rows[] = {{{{1, 0}, 1}, {}, {}, false, true}, {{{1, 1}, 1}}};
    data::Membership facts[] = {{{}, rows[0].member, 1}, {{}, rows[1].member, 2}};
    data::Relation hard[] = {data::Relation::video};
    data::Partition part[] = {{0}};
    Weight weights[] = {{0, 1}};
    auto result = allocate({rows, weights, {part, hard}, facts});
    ASSERT_TRUE(result.valid());
    EXPECT_FALSE(result.rows[0].assigned);
    EXPECT_EQ(result.rows[1].assigned, 0u);
    EXPECT_TRUE(allocate({{}, weights, {part}}).valid());
    weights[0].partition = 1;
    EXPECT_THROW((void)allocate({rows, weights, {part}}), std::invalid_argument);
}
} // namespace didpix::apps::splitter
