#include <didpix/apps/annotator/draft.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

namespace {

ann::Document original() {
    auto schema =
        std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{1, "dog"}, {2, "cat"}});
    return ann::Document(schema, 7, {{1, 8, 8, 128, 1}, 10, 10, 1 << 20},
                         {{{{1, 0}, 10, 1, {{1}}}}});
}

Gesture change() {
    ann::Record cat{{{1, 1}, 10, 1, {{2}}}};
    return {{7, "relabel", {{1, 0, cat}}}};
}

} // namespace

TEST(Draft, CompetingTabsWithSameNumericHead) {
    Draft a({22, 7}, 1, original(), 1 << 20), b({22, 7}, 2, original(), 1 << 20);
    a.apply(preview(a.history().document(), change()));
    b.apply(preview(b.history().document(), change()));
    auto first = a.begin(), second = b.begin();
    EXPECT_THROW(b.finish(first, Outcome::accepted, {22, 8}), ann::Conflict);
    a.finish(first, Outcome::accepted, {22, 8});
    b.finish(second, Outcome::conflict, {22, 8});
    EXPECT_EQ(a.status(), Status::saved);
    EXPECT_EQ(b.status(), Status::conflict);
    EXPECT_EQ(b.history().pending().size(), 1u);
    EXPECT_EQ(b.durable().revision, 7u);
    EXPECT_THROW((void)b.begin(), ann::Conflict);
}

TEST(Draft, DelayedSaveCannotAcknowledgeUndoAndOfflineRetry) {
    Draft d({22, 7}, 1, original(), 1 << 20);
    d.apply(preview(d.history().document(), change()));
    auto sent = d.begin();
    d.undo(8);
    d.finish(sent, Outcome::accepted, {22, 8});
    EXPECT_EQ(d.status(), Status::pending);
    auto retry = d.begin();
    EXPECT_EQ(retry.expected.revision, 8u);
    d.finish(retry, Outcome::offline, {22, 8});
    EXPECT_EQ(d.status(), Status::offline);
    auto fresh = d.begin();
    EXPECT_THROW(d.finish(retry, Outcome::accepted, {22, 9}), ann::Conflict);
    d.finish(fresh, Outcome::accepted, {22, 9});
    EXPECT_TRUE(d.history().pending().empty());
    EXPECT_EQ(d.history().document().find(1)->object.labels[0].id, 1u);
}

TEST(Draft, RehydrateUnsavedUndoOnFreshDocument) {
    Event events[]{{7, ann::Direction::apply, change(), true}, {8, ann::Direction::undo}};
    auto recovered = recover({22, 7}, 42, original(), events, 1 << 20);
    EXPECT_EQ(recovered.status(), Status::pending);
    EXPECT_EQ(recovered.durable().revision, 8u);
    EXPECT_EQ(recovered.history().document().find(1)->object.labels[0].id, 1u);
    recovered.redo(9);
    EXPECT_EQ(recovered.history().document().find(1)->object.labels[0].id, 2u);
    events[1].head = 9;
    EXPECT_THROW((void)recover({22, 7}, 42, original(), events, 1 << 20), ann::Conflict);
}

TEST(Draft, RejectForeignAndLateReceiptsWithoutDroppingTheLocalEdit) {
    Draft draft({4, 7}, 99, original(), 1 << 20);
    draft.apply(preview(draft.history().document(), change()));
    auto sent = draft.begin();
    EXPECT_THROW(draft.finish(sent, Outcome::accepted, {3, 8}), ann::Conflict);
    EXPECT_THROW(draft.finish(sent, Outcome::accepted, {4, 9}), ann::Conflict);
    EXPECT_EQ(draft.status(), Status::saving);
    EXPECT_EQ(draft.history().pending().size(), 1u);
    draft.finish(sent, Outcome::offline, {4, 7});
    EXPECT_EQ(draft.history().document().find(1)->object.labels[0].id, 2u);
}

} // namespace didpix::apps::annotator
