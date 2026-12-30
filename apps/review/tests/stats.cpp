#include <didpix/apps/review/stats.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

namespace {

Audit session(Mode mode, Budget budget = {3, 3334}, data::Id excluded = 4) {
    Sample rows[]{{{{1, 1}, 2}, 5, 4, Partition::train, true},
                  {{{1, 2}, 1}, 5, 4, Partition::train, true},
                  {{{1, 3}, 1}, 5, 4, Partition::train, true},
                  {{{1, excluded}, 1}, 5, 4, Partition::test, true}};
    auto queue = choose(Scope({1, 7}, rows), {4, 5, budget, mode});
    auto visit = [&](size_t i, ann::Verdict verdict) {
        auto ref = queue.items[i].sample.ref;
        Finding finding{i + 1, {1, 7}, ref, {4, 2}, {6, 3}, Issue::geometry};
        if (!i) {
            finding.flagged = false;
        }
        ann::ReviewEvent event{{6, 3}, 1,     2, ann::Role::reviewer, 3, verdict, "inspection", "",
                               {},     i + 1, {}};
        return Visit{ref, 900000, {Decision(finding, event)}};
    };
    return Audit(queue,
                 {visit(0, ann::Verdict::confirm),
                  visit(1, mode == Mode::uniform ? ann::Verdict::reject : ann::Verdict::confirm),
                  {queue.items[2].sample.ref, 900000}});
}

} // namespace

TEST(Stats, SeparateAuditAndIncludeCleanTime) {
    auto result = compare(session(Mode::uniform), session(Mode::ranked));
    EXPECT_EQ(result.gain_per_hour, 2);
    EXPECT_EQ(result.uniform.work.override_rate(), 1);
    EXPECT_EQ(result.ranked.work.unknown, 1u);
    EXPECT_EQ(result.ranked.work.classes, 1u);
    EXPECT_EQ(result.ranked.audit.missed, 1u);
    EXPECT_EQ(result.ranked.audit.per_hour(), 4);
}

TEST(Stats, CountRepeatedCategoriesAcrossUnorderedVisits) {
    std::vector<Sample> samples;
    for (unsigned i = 0; i < 24; ++i) {
        samples.push_back({{{1, i}, 1}, i % 3, 4, Partition::train, true});
    }
    Scope scope({1, 7}, samples);
    auto q = choose(scope, {8, 12, {24, 0}});
    std::vector<Visit> visits;
    for (const auto &item : q.items) {
        visits.push_back({item.sample.ref, 10, {}});
    }
    const auto report = summary(Audit(std::move(q), std::move(visits)));
    EXPECT_EQ(report.work.classes, 3u);
    EXPECT_EQ(report.work.visits, 24u);
}

TEST(Stats, NoComparisonForPartialOrUnequalSpending) {
    auto u = session(Mode::uniform), r = session(Mode::ranked);
    Audit empty(r.queue(), {});
    EXPECT_EQ(summary(empty).pending, 3u);
    EXPECT_FALSE(summary(empty).work.per_hour());
    EXPECT_FALSE(summary(empty).work.override_rate());
    EXPECT_THROW((void)compare(u, empty), std::invalid_argument);
    EXPECT_THROW((void)compare(u, session(Mode::ranked, {4, 3334})), std::invalid_argument);
    EXPECT_THROW((void)compare(session(Mode::uniform, {3, 3334, 2699999}),
                               session(Mode::ranked, {3, 3334, 2699999})),
                 std::invalid_argument);
}

TEST(Stats, TimeOverflowIsReported) {
    auto q = session(Mode::uniform);
    Audit long_run(q.queue(), {{q.queue().items[1].sample.ref, UINT64_MAX},
                               {q.queue().items[2].sample.ref, 1}});
    EXPECT_THROW((void)summary(long_run), std::overflow_error);
}

TEST(Stats, ExcludedCohortsMustReferToTheSameSamples) {
    auto u = session(Mode::uniform);
    auto r = session(Mode::ranked, {3, 3334}, 99);
    ASSERT_EQ(u.queue().excluded.size(), 1u);
    EXPECT_THROW((void)compare(u, r), std::invalid_argument);
}
} // namespace didpix::apps::review
