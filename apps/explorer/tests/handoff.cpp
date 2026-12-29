#include <didpix/apps/explorer/handoff.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::explorer {

TEST(Handoff, ExplicitScanRejectsPartialMembershipAndInsufficientBudgets) {
    data::Slot slot{
        .role = 2, .state = data::Availability::available, .asset = data::Version{8, 1}};
    data::Sample rows[]{{.ref = {{1, 7}, 1}, .slots = {&slot, 1}}, {{{1, 53}, 1}}};
    data::Snapshot s({{1, 1}}, rows);
    auto matches = collect(s, {}, {.rows = 2});
    EXPECT_EQ(matches.examined, 2u);
    EXPECT_EQ(matches.matches.items().size(), 2u);
    auto visible = select(page(s, {}, 1), 2);
    ASSERT_EQ(visible.items().size(), 1u);
    EXPECT_EQ(visible.items()[0].role, 2u);
    EXPECT_THROW((void)select(page(s), 2), std::invalid_argument);
    EXPECT_THROW((void)collect(s, {}, {.rows = 1}), std::length_error);
    EXPECT_THROW((void)collect(s, {}, {.output = 1}), std::length_error);
    data::Snapshot partial({.version = {1, 1}, .complete = false}, rows);
    EXPECT_THROW((void)collect(partial, {}, {}), std::invalid_argument);
}

TEST(Handoff, NoSilentReplacementsOrPartialQueue) {
    data::Sample before[]{{{{1, 1}, 1}}, {{{1, 2}, 1}}, {{{1, 3}, 1}}, {{{1, 4}, 1}}};
    auto saved = select(page(data::Snapshot({{1, 2}}, before)));
    data::Sample after[]{{{{1, 1}, 1}}, {{{1, 2}, 2}}, {.ref = {{1, 4}, 1}, .quarantined = true}};
    auto result = reopen(saved, data::Snapshot({{1, 3}}, after));
    ASSERT_FALSE(result.ready);
    ASSERT_EQ(result.evidence.size(), 4u);
    EXPECT_EQ(result.evidence[0].state, data::Resolution::unchanged);
    EXPECT_EQ(result.evidence[1].state, data::Resolution::changed);
    EXPECT_EQ(result.evidence[2].state, data::Resolution::removed);
    EXPECT_EQ(result.evidence[3].state, data::Resolution::unavailable);
    EXPECT_EQ(saved.items()[1].sample.revision, 1u);
    EXPECT_THROW((void)reopen(saved, data::Snapshot({{2, 3}}, {})), std::invalid_argument);
}

TEST(Handoff, ObjectAmbiguityAndIndependentParentRevisions) {
    data::Document doc{{7, 3}, 1};
    data::Label objects[]{{{7, {10, 1}}, 3}, {{7, {10, 2}}, 3}};
    data::Sample row{
        .ref = {{1, 4}, 2}, .documents = {&doc, 1}, .labels = objects, .labels_complete = true};
    data::Subject subject{{{1, 4}, 1}, objects[0].focus};
    data::Selection original({1, 1}, data::Level::object, {&subject, 1});
    auto rejected = reopen(original, data::Snapshot({{1, 2}}, {&row, 1}));
    EXPECT_FALSE(rejected.ready);
    EXPECT_EQ(rejected.evidence.at(0).state, data::Resolution::ambiguous);
    row.labels = {objects, 1};
    auto accepted = reopen(original, data::Snapshot({{1, 3}}, {&row, 1}));
    ASSERT_TRUE(accepted.ready);
    EXPECT_EQ(accepted.ready->version(), (data::Version{1, 3}));
    EXPECT_EQ(accepted.ready->items()[0].sample.revision, 2u);
    EXPECT_EQ(accepted.ready->items()[0].object, subject.object);
}

} // namespace didpix::apps::explorer
