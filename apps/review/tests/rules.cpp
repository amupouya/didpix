#include <didpix/apps/review/rules.hpp>
#include <gtest/gtest.h>

#include <stop_token>

namespace didpix::apps::review {

namespace {

Audit corrected(const Scope &scope, unsigned audit = 0) {
    auto q = choose(scope, {8, 12, {3, audit}});
    std::vector<Visit> visits;
    for (auto &p : q.items) {
        auto ref = p.sample.ref;
        auto id = ref.key.id;
        Finding finding{
            id, {1, 7}, ref, {4, 2}, {6, 3}, Issue::category, Box{{6, 3}, 5, {0, 0, 2, 2}}};
        ann::ReviewEvent event{
            {6, 3}, 1,  2, ann::Role::reviewer, 3, ann::Verdict::correct, "wrong class", "",
            {},     id, {}};
        Correction result{{1, 8}, {ref.key, 2}, {4, 3}, Box{{6, 4}, 9, {0, 0, 2, 2}}};
        visits.push_back({ref, 10, {Decision(finding, event, result)}});
    }
    return Audit(std::move(q), std::move(visits));
}

Scope cohort(bool burst) {
    Sample rows[]{{{{1, 1}, 1}, 5, 4, Partition::train, true},
                  {{{1, 2}, 1}, 5, 4, Partition::train, true},
                  {{{1, 3}, 1}, 5, 4, Partition::train, true},
                  {{{1, 4}, 1}, 5, 4, Partition::validation, true}};
    data::Group video{data::Relation::video, 5, 8};
    data::Membership links[]{{video, rows[0].ref, 1}, {video, rows[1].ref, 2}};
    return Scope({1, 7}, rows, std::span(links).first(burst ? 2 : 0));
}

} // namespace

TEST(Rules, OneExamplePerBurstAndNoFrozenImpact) {
    auto s = cohort(true);
    auto report = corrected(s);
    auto rules = suggest(s, report);
    ASSERT_EQ(rules.size(), 1u);
    EXPECT_EQ(rules[0].from, 5u);
    EXPECT_EQ(rules[0].to, 9u);
    EXPECT_EQ(rules[0].eligible, 3u);
    EXPECT_EQ(rules[0].corrections, 3u);
    ASSERT_EQ(rules[0].examples.size(), 2u);
    EXPECT_EQ(report.decision(rules[0].examples.back()).finding().sample.key.id, 3u);
    EXPECT_TRUE(suggest(s, report, 3).empty());
}

TEST(Rules, ExcludeAuditAndNeverLearnFromOneCorrection) {
    auto s = cohort(false);
    auto report = corrected(s, 3334);
    auto rule = suggest(s, report).at(0);
    EXPECT_EQ(rule.corrections, 2u);
    EXPECT_EQ(rule.eligible, 2u);
    for (auto e : rule.examples) {
        EXPECT_NE(e.position, 0u);
    }
    EXPECT_TRUE(suggest(s, corrected(s, 6667)).empty());
    EXPECT_THROW((void)suggest(s, report, 1), std::invalid_argument);
    EXPECT_THROW((void)suggest(Scope({1, 8}, {}), report), std::invalid_argument);
}

TEST(Rules, RespectCancellationAndOutputCaps) {
    auto s = cohort(false);
    auto report = corrected(s);
    EXPECT_THROW((void)suggest(s, report, 2, {.output = 0}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)suggest(s, report, 2, {.stop = stop.get_token()}), std::runtime_error);
}

} // namespace didpix::apps::review
