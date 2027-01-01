#include <didpix/apps/review/queue.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::review {

namespace {

std::vector<Sample> samples(unsigned n) {
    std::vector<Sample> result;
    for (unsigned i = 0; i < n; ++i) {
        result.push_back({{{3, i}, 1}, i % 2, 5, Partition::train, true});
    }
    return result;
}

} // namespace

TEST(Queue, SameAuditAcrossModesAndReorderedInputs) {
    auto rows = samples(101);
    rows[0].partition = Partition::test;
    Scope scope({3, 5}, rows);
    Config c{4, 123, {40}};
    auto uniform = choose(scope, c);
    std::ranges::reverse(rows);
    c.mode = Mode::ranked;
    c.quotas = {{Axis::category, 1, 7}, {Axis::source, 5, 100}};
    auto ranked = choose(Scope({3, 5}, rows), c);
    ASSERT_EQ(ranked.audit, 4u);
    ASSERT_EQ(ranked.items.size(), 40u);
    for (size_t i = 0; i < 4; i++) {
        EXPECT_EQ(ranked.items[i].sample.ref, uniform.items[i].sample.ref);
    }
    EXPECT_EQ(ranked.coverage[0].shortfall(), 0u);
    EXPECT_EQ(ranked.coverage[1].shortfall(), 64u);
    EXPECT_EQ(ranked.excluded.size(), 1u);
    auto second = choose(scope, c);
    for (size_t i = 0; i < 40; ++i) {
        EXPECT_EQ(second.items[i].sample.ref, ranked.items[i].sample.ref);
        EXPECT_FALSE(explain(ranked.items[i].reason).empty());
    }
}

TEST(Queue, ShortRankedQueuePreservesCanonicalTiesAndSeededAudit) {
    auto rows = samples(1024);
    std::vector<Evidence> risk;
    for (auto &row : rows) {
        row.category = 1;
        risk.push_back({row.ref, {.5, .5, .5}});
    }
    Scope scope({3, 2}, rows);
    Config config{4, 5, {64, 0}, Mode::ranked};
    auto q = choose(scope, config, risk);
    ASSERT_EQ(q.items.size(), 64u);
    for (size_t i = 0; i < 64; ++i) {
        EXPECT_EQ(q.items[i].sample.ref, rows[i].ref);
    }
    config.budget.audit_bp = 2500;
    auto audited = choose(scope, config, risk);
    ASSERT_EQ(audited.items.size(), 64u);
    std::vector<bool> seen(1024);
    for (size_t i = 0; i < 16; ++i) {
        EXPECT_EQ(audited.items[i].reason, Reason::audit);
        seen[audited.items[i].sample.ref.key.id] = true;
    }
    size_t j = 0;
    for (size_t i = 16; i < 64; ++i) {
        while (seen[j]) {
            ++j;
        }
        EXPECT_EQ(audited.items[i].sample.ref, rows[j++].ref);
    }
}

TEST(Queue, CorrelatedRowsWaitUntilDistinctGroupsAreUsed) {
    auto rows = samples(3);
    for (auto &row : rows) {
        row.category = 1;
    }
    data::Group burst{data::Relation::duplicate, 1, 4};
    data::Membership links[]{{burst, rows[0].ref, 1}, {burst, rows[1].ref, 2}};
    Scope s({3, 2}, rows, links);
    Evidence risk[]{
        {rows[0].ref, {1, 1, 1}}, {rows[1].ref, {.8, .8, .8}}, {rows[2].ref, {0, 0, 0}}};
    auto q = choose(s, {4, 5, {3, 0}, Mode::ranked}, risk);
    ASSERT_EQ(q.items.size(), 3u);
    EXPECT_EQ(q.items[0].sample.ref, rows[0].ref);
    EXPECT_EQ(q.items[1].sample.ref, rows[2].ref);
    EXPECT_TRUE(q.items[2].repeat);
    EXPECT_EQ(q.items[2].sample.ref, rows[1].ref);
}

TEST(Queue, BoundedDiversityAndMissingQuota) {
    auto rows = samples(3);
    Scope s({3, 1}, rows);
    float x[]{0, .1, 1};
    std::vector<Embedding> e;
    std::vector<Evidence> risk;
    for (unsigned i = 0; i < 3; i++) {
        e.push_back({rows[i].ref, {x + i, 1}});
        risk.push_back({rows[i].ref, {.5, .5, .5}});
    }
    Config c{8, 12, {2, 0}, Mode::ranked, {}, {{Axis::source, 99, 1}}, 3, data::Version{6, 1}};
    auto q = choose(s, c, risk, e);
    ASSERT_EQ(q.items.size(), 2u);
    EXPECT_EQ(q.items[1].sample.ref, rows[2].ref);
    EXPECT_EQ(q.items[1].reason, Reason::diversity);
    EXPECT_EQ(q.coverage[0].shortfall(), 1u);
    c.max_features = 1;
    EXPECT_THROW((void)choose(s, c, risk, e), std::length_error);
}

} // namespace didpix::apps::review
