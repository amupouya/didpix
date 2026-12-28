#include <didpix/ann/revision.hpp>
#include <gtest/gtest.h>
#include <limits>

namespace didpix::ann {

namespace {

constexpr EditLimits limits{{1, 8, 8, 128, 1}, 10, 10, 1 << 20};

auto schema() {
    return std::make_shared<const Schema>(1, std::vector<Class>{{1, "cat"}, {2, "dog"}});
}

Record row(std::uint64_t version, ClassId label = 1) {
    return Record{Object{{7, version}, 42, 1, {{label}}}};
}

auto draft(const Revisions &h, ClassId label = 2) {
    const auto &d = h.document();
    auto v = d.find(7)->object.key.version;
    return std::make_shared<const Edit>(d.preview({d.head(), "fix", {{7, v, row(v + 1, label)}}}));
}

TEST(Revision, ConcurrentPreviewsAndMonotoneUndo) {
    Revisions h(Document(schema(), 7, limits, {row(0)}), 1 << 20);
    auto a = draft(h), b = draft(h);
    h.apply(a);
    EXPECT_THROW(h.apply(b), Conflict);
    EXPECT_EQ(b->changes()[0].after->object.labels.front().id, 2u);
    EXPECT_EQ(h.document().head(), 8u);
    EXPECT_THROW(h.undo(7), Conflict);
    h.undo(8);
    EXPECT_EQ(h.document().head(), 9u);
    EXPECT_EQ(h.document().find(7)->object.labels.front().id, 1u);
    EXPECT_THROW(h.apply(b), Conflict);
    h.redo(9);
    EXPECT_EQ(h.document().head(), 10u);
    EXPECT_EQ(h.document().find(7)->object.labels.front().id, 2u);
    EXPECT_EQ(h.pending().size(), 3u);
    EXPECT_EQ(h.saved(), 7u);
    EXPECT_THROW(h.acknowledge(8), Conflict);
    h.acknowledge(10);
    EXPECT_TRUE(h.pending().empty());
}

TEST(Revision, ForkRetainsUnsavedAuditAndDropsRedo) {
    Revisions h(Document(schema(), 0, limits, {row(0)}), 1 << 20);
    h.apply(draft(h));
    h.undo(1);
    h.apply(draft(h, 1));
    EXPECT_THROW(h.redo(3), std::out_of_range);
    ASSERT_EQ(h.pending().size(), 3u);
    EXPECT_EQ(h.pending().front().edit->changes()[0].after->object.labels.front().id, 2u);
    const auto charged = h.bytes();
    h.acknowledge(3);
    EXPECT_LT(h.bytes(), charged);
    EXPECT_EQ(h.undo_count(), 1u);
}

TEST(Revision, WholeGestureEvictionAndProtectedHead) {
    Revisions probe(Document(schema(), 0, limits, {row(0)}), 1 << 20);
    probe.apply(draft(probe));
    const auto one = probe.bytes();
    Revisions h(Document(schema(), 0, limits, {row(0)}), one);
    h.apply(draft(h));
    auto second = draft(h);
    EXPECT_THROW(h.apply(second), std::length_error);
    EXPECT_EQ(h.document().head(), 1u);
    EXPECT_EQ(h.bytes(), one);
    h.acknowledge(1);
    h.apply(second);
    EXPECT_EQ(h.floor(), 1u);
    EXPECT_EQ(h.undo_count(), 1u);
    h.acknowledge(2);
    h.undo(2);
    EXPECT_THROW(h.undo(3), std::out_of_range);
    Revisions tiny(Document(schema(), 0, limits, {row(0)}), one - 1);
    EXPECT_THROW(tiny.apply(draft(tiny)), std::length_error);
    EXPECT_EQ(tiny.bytes(), 0u);
}

TEST(Revision, RejectsForeignCancelledAndOverflowWithoutPublication) {
    Revisions a(Document(schema(), 0, limits, {row(0)}), 1 << 20);
    Revisions b(Document(schema(), 0, limits, {row(0)}), 1 << 20);
    EXPECT_THROW(a.apply(draft(b)), Conflict);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(a.apply(draft(a), stop.get_token()), std::runtime_error);
    EXPECT_EQ(a.document().head(), 0u);
    EXPECT_TRUE(a.pending().empty());
    Revisions full(Document(schema(), UINT64_MAX, limits, {row(0)}), 1 << 20);
    EXPECT_THROW(full.apply(draft(full)), std::overflow_error);
    EXPECT_TRUE(full.pending().empty());
}

TEST(Revision, TileGestureUndoAndRedoRoundTrip) {
    std::map<ObjectId, mask::Tiles> masks;
    const mask::Shape size{4096, 4096};
    masks.emplace(7, mask::Tiles(size, {128, 128}));
    Revisions h(Document(schema(), 0, limits, {row(0)}, {}, {}, std::move(masks)), 65536);
    auto e = h.document().paint({0, "seam", {{7, 0, row(1)}}}, 7,
                                mask::Runs(size, {{0, 0, 127, 129}}), mask::Ink::paint, {2, 2});
    h.apply(std::make_shared<const Edit>(std::move(e)));
    EXPECT_TRUE(h.document().mask(7).occupied({128, 0}));
    h.undo(1);
    EXPECT_EQ(h.document().mask(7).size(), 0u);
    h.redo(2);
    EXPECT_TRUE(h.document().mask(7).occupied({127, 0}));
    EXPECT_TRUE(h.document().mask(7).occupied({128, 0}));
    EXPECT_FALSE(h.document().mask(7).occupied({129, 0}));
}

TEST(Revision, HumanAcceptanceReviewCorrectionAndUndo) {
    Context c{42, 3, 7, 1, 6, 7, 8, 9};
    Proposal p({8, 9, c, .75, "new"});
    Revisions h(Document(schema(), 7, limits, {}, {p}), 1 << 20);
    const auto &doc = h.document();
    Batch batch{7, "accept", {{7, {}, row(0)}}, {{8, c, {Disposition::accepted, 2, 3, "ok"}, 7}}};
    h.apply(std::make_shared<const Edit>(doc.preview(batch)));
    ReviewEvent e{{7, 0}, 1, 2, Role::annotator, 4, Verdict::submit, "ready", ""};
    h.apply(std::make_shared<const Edit>(doc.review(8, {e})));
    e.role = Role::reviewer;
    e.author = 3;
    e.verdict = Verdict::approve;
    EXPECT_THROW((void)doc.review(9, {e, e}), std::invalid_argument);
    h.apply(std::make_shared<const Edit>(doc.review(9, {e})));
    EXPECT_TRUE(doc.find(7)->review->approved({7, 0}));
    h.apply(draft(h, 2));
    EXPECT_EQ(doc.find(7)->review->stage(), Stage::draft);
    EXPECT_THROW((void)doc.review(11, {e}), Conflict);
    h.undo(11);
    EXPECT_TRUE(doc.find(7)->review->approved({7, 0}));
    EXPECT_EQ(doc.proposal(8).history().front().result, doc.find(7)->object.key);
    EXPECT_EQ(doc.head(), 12u);
}

} // namespace

} // namespace didpix::ann
