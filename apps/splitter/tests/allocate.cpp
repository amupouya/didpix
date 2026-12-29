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
    auto impossible = allocate(request, {.retries = 0});
    EXPECT_EQ(impossible.constraints.impossible_label, 91u);
    EXPECT_EQ(impossible.attempts, 0u);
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

TEST(SplitterAllocate, ASearchLimitIsNotProofOfAnImpossibleQuota) {
    data::Assignment rows[] = {{{{7, 0}, 1}}, {{{7, 1}, 1}}};
    data::Partition parts[] = {{0}, {1}};
    Weight shares[] = {{0, 1}, {1, 1}};
    data::Support support[] = {{rows[0].member, 8, 2}, {rows[1].member, 8, 2}};
    // Total support is sufficient. No subset of two even counts sums to three.
    data::Quota quotas[] = {{0, 8, 3, 3}};
    Request request{rows, shares, {parts, {}, {}, support, quotas}};
    auto short_run = allocate(request, {.retries = 0});
    EXPECT_EQ(short_run.status, Status::exhausted);
    EXPECT_TRUE(short_run.limited);
    EXPECT_FALSE(short_run.valid());
    auto exhaustive = allocate(request);
    EXPECT_EQ(exhaustive.status, Status::infeasible);
    EXPECT_FALSE(exhaustive.limited);
    EXPECT_GT(exhaustive.constraints.quota, 0u);
    parts[0].capacity = 0;
    parts[1].capacity = 1;
    EXPECT_TRUE(allocate(request).constraints.insufficient_capacity);
}

// Direct truth table over four samples. The oracle uses no component,
// search, target or validation routines from the library.
TEST(SplitterAllocate, ExhaustiveSmallProblemsAgreeWithIndependentOracle) {
    data::Assignment rows[4]{};
    for (int i = 0; i < 4; ++i) {
        rows[i].member = {{1, uint64_t(i)}, 2};
        rows[i].interval = data::Window{2 * i, 2 * i + 1};
        rows[i].timebase = 1;
    }
    data::Partition parts[] = {{0, false, 4, 0}, {1, false, 4, 1}};
    Weight weights[] = {{1, 1}, {0, 1}};
    data::Relation video[] = {data::Relation::video};
    data::Membership facts[] = {{{}, rows[0].member, 3}, {{}, rows[2].member, 4}};
    data::Support support[] = {{rows[0].member, 3, 1}, {rows[3].member, 3, 2}};
    data::Quota q[] = {{1, 3, 0, 3}};
    data::Forbid ban[] = {{rows[1].member, 1}};
    for (unsigned test = 0; test < 256; ++test) {
        SCOPED_TRACE(test);
        bool grouped = test & 1, temporal = test & 2, banned = test & 4, locked = test & 8;
        parts[0].capacity = 1 + ((test >> 4) & 3);
        q[0].minimum = (test >> 6) & 3;
        rows[3].previous = locked ? std::optional<data::Id>{1} : std::nullopt;
        data::Rules rules{parts,
                          std::span(video).first(grouped),
                          std::span(ban).first(banned),
                          support,
                          q,
                          temporal,
                          1};
        int minimum = 5;
        for (unsigned bits = 0; bits < 16; ++bits) {
            auto right = [&](int i) { return int((bits >> i) & 1); };
            int n = right(0) + right(1) + right(2) + right(3);
            if ((grouped && right(0) != right(2)) || (locked && !right(3)) ||
                (banned && right(1)) || size_t(4 - n) > parts[0].capacity ||
                uint64_t(right(0) + 2 * right(3)) < q[0].minimum) {
                continue;
            }
            if (temporal && (right(0) > right(1) || right(1) > right(2) || right(2) > right(3))) {
                continue;
            }
            minimum = std::min(minimum, std::abs(2 - n));
        }
        auto result = allocate({rows, weights, rules, facts}, {.seed = test, .stratified = true});
        ASSERT_EQ(result.valid(), minimum != 5);
        ASSERT_FALSE(result.limited);
        if (minimum == 5) {
            EXPECT_EQ(result.status, Status::infeasible);
        } else {
            auto n = std::ranges::count_if(result.rows,
                                           [](const auto &row) { return row.assigned == 1; });
            EXPECT_EQ(std::abs(2 - n), minimum);
            EXPECT_EQ(result.status, minimum ? Status::approximate : Status::matched);
        }
    }
}

TEST(SplitterAllocate, SoftStratificationBalancesRareLabelsWithoutQuotas) {
    std::vector<data::Assignment> rows;
    std::vector<data::Support> labels;
    for (size_t i = 0; i < 60; ++i) {
        rows.push_back({{{8, i}, 1}});
        labels.push_back({rows.back().member, 91, 1});
        if (i < 6) {
            labels.push_back({rows.back().member, 205, 1});
        }
    }
    data::Partition parts[] = {{0}, {1}, {2}};
    Weight weights[] = {{0, 1}, {1, 1}, {2, 1}};
    auto result =
        allocate({rows, weights, {parts, {}, {}, labels}}, {.seed = 8, .stratified = true});
    ASSERT_EQ(result.status, Status::matched);
    ASSERT_EQ(result.check.report().totals.size(), 6u);
    for (auto cell : result.check.report().totals) {
        EXPECT_EQ(cell.count, cell.label == 91 ? 20u : 2u);
    }
}

TEST(SplitterAllocate, BudgetAndCancellationApplyToTheWholeRequest) {
    data::Assignment rows[] = {{{{1, 1}, 0}}, {{{1, 2}, 0}}};
    data::Partition parts[] = {{0}, {1}};
    Weight weights[] = {{0, 1}, {1, 1}};
    Request request{rows, weights, {parts}};
    EXPECT_THROW((void)allocate(request, {.limits = {.rows = 1}}), std::length_error);
    EXPECT_THROW((void)allocate(request, {.limits = {.output = 1}}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)allocate(request, {.limits = {.stop = stop.get_token()}}), data::Cancelled);
}
} // namespace didpix::apps::splitter
