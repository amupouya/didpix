#include <didpix/data/change.hpp>
#include <gtest/gtest.h>

namespace didpix::data {

TEST(Change, PreviewAndCompensationPinRevisionsAndRetainDraft) {
    Sample rows[]{{.ref = {{1, 2}, 1}, .locator = "a"}, {{{1, 3}, 2}}};
    Dataset base(Snapshot({{1, 7}}, rows, 1));
    auto r = rows[0];
    r.ref.revision = 2;
    r.quarantined = true;
    Write write{r.ref.key, 1, r};
    Proposal p{1, {1, 7}, {{1, 8}, {{1, 7}}}, {&write, 1}};
    Preview first(base, p), racing(base, p);
    auto next = first.apply(base);
    EXPECT_EQ(first.copies().shared, 1u);
    EXPECT_TRUE(next.snapshot().at(0).quarantined);
    EXPECT_FALSE(base.snapshot().at(0).quarantined);
    EXPECT_THROW((void)racing.apply(next), Rejected);
    EXPECT_TRUE(racing.candidate().snapshot().at(0).quarantined);
    auto restore = first.compensate(next, 9);
    EXPECT_EQ(restore.snapshot().version().revision, 9u);
    EXPECT_FALSE(restore.snapshot().at(0).quarantined);
    EXPECT_THROW((void)first.compensate(restore, 10), Rejected);
    p.retain_inverse = false;
    Preview narrow(base, p);
    EXPECT_THROW((void)narrow.compensate(narrow.apply(base), 9), Rejected);
}

TEST(Change, InvalidLastRowNoOpAndCancellation) {
    Sample rows[]{{{{2, 1}, 2}}, {{{2, 2}, 1}}};
    Dataset s(Snapshot({{2, 4}}, rows));
    Write w[]{{{2, 1}, 2, {}}, {{2, 2}, 0, {}}};
    Proposal p{8, {2, 4}, {{2, 5}, {{2, 4}}}, w};
    EXPECT_THROW((void)Preview(s, p), Rejected);
    EXPECT_EQ(s.snapshot().size(), 2u);
    w[1].expected = 1;
    Preview plan(s, p);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)plan.apply(s, {.stop = stop.get_token()}), Cancelled);
    auto next = plan.apply(s);
    EXPECT_EQ(next.snapshot().size(), 0u);
    Write restore{{2, 1}, {}, rows[0]};
    EXPECT_THROW(Preview(next, (Proposal{1, {2, 5}, {{2, 6}, {{2, 5}}}, {&restore, 1}})), Rejected);
    auto same = Preview(s, {1, {2, 4}, {{2, 5}, {{2, 4}}}, {}}).apply(s);
    EXPECT_EQ(same.snapshot().version(), s.snapshot().version());
}

TEST(Change, SharedDocumentMustAdvanceTogether) {
    Document old{{8, 3}, 9}, next{{8, 4}, 9};
    Sample rows[]{{.ref = {{1, 0}, 1}, .documents = {&old, 1}},
                  {.ref = {{1, 1}, 1}, .documents = {&old, 1}}};
    Dataset base(Snapshot({{1, 7}}, rows));
    Write w[2];
    for (int i = 0; i < 2; ++i) {
        auto n = rows[i];
        n.ref.revision++;
        n.documents = {&next, 1};
        w[i] = {n.ref.key, 1, n, {&old.head, 1}};
    }
    Proposal p{9, {1, 7}, {{1, 8}, {{1, 7}}}, {w, 1}};
    EXPECT_THROW((void)Preview(base, p), Rejected);
    p.writes = w;
    Preview plan(base, p);
    ASSERT_EQ(plan.changes().size(), 2u);
    EXPECT_EQ(plan.candidate().snapshot().at(1).documents[0].head.revision, 4u);
}

TEST(Change, ProtectedMemberCannotDisappearFromReplacementTables) {
    Sample row{{{1, 5}, 0}};
    Tables t;
    t.partitions = {{1, true}};
    t.assignments = {{row.ref, 1, 1, true}};
    Manifest m{.version = {1, 0}, .partitions = Version{1, 2}};
    Dataset base(Snapshot(m, {&row, 1}), t);
    Write w{row.ref.key, 0, {}};
    m.parents = {m.version};
    m.version.revision++;
    m.partitions->revision++;
    t.assignments.clear();
    Proposal p{1, {1, 0}, m, {&w, 1}, &t};
    EXPECT_THROW((void)Preview(base, p), Rejected);
    EXPECT_TRUE(base.snapshot().find(row.ref.key));
}

TEST(Change, SchemaMigrationChecksEveryDocumentBeforePublication) {
    Document original{{1, 2}, 1}, updated{{1, 3}, 2};
    Sample row{.ref = {{1, 1}, 2}, .documents = {&original, 1}};
    Manifest m{.version = {1, 1}, .schema = Version{4, 1}};
    Dataset state(Snapshot(m, {&row, 1}));
    m.parents = {m.version};
    m.version.revision++;
    m.schema->revision++;
    Proposal p{1, {1, 1}, m, {}};
    EXPECT_THROW((void)Preview(state, p), Rejected);
    row.documents = {&updated, 1};
    ++row.ref.revision;
    Write edit{row.ref.key, 2, row, {&original.head, 1}};
    p.writes = {&edit, 1};
    Preview preview(state, p);
    EXPECT_EQ(preview.candidate().snapshot().at(0).documents[0].schema, 2u);
    EXPECT_TRUE(preview.manifest_changes().test(static_cast<std::size_t>(Aspect::schema)));
    EXPECT_THROW((void)Preview(state, p, Limits{.bytes = 1}), std::length_error);
}

TEST(Change, GroupMovesValidateFinalAssignmentsAndKeepFrozenMembers) {
    Sample rows[]{{{{1, 1}, 1}}, {{{1, 2}, 1}}, {{{1, 3}, 1}}};
    Tables t;
    t.groups = {{{}, rows[0].ref, 1}, {{}, rows[1].ref, 2}};
    t.hard = {Relation::video};
    t.partitions = {{1}, {2}, {3, true}};
    t.assignments = {{rows[0].ref, 1, 1}, {rows[1].ref, 1, 1}, {rows[2].ref, 3, 3, true}};
    Manifest m{.version = {1, 0}, .groups = Version{1, 1}, .partitions = Version{2, 1}};
    Dataset state(Snapshot(m, rows), t);
    m.parents = {m.version};
    m.version.revision++;
    m.partitions->revision++;
    Proposal p{1, {1, 0}, m, {}, &t};
    t.assignments[0].assigned = 2;
    EXPECT_THROW((void)Preview(state, p), Rejected);
    t.assignments[1].assigned = 2;
    Preview plan(state, p);
    t.assignments[2].previous = 2;
    t.assignments[2].assigned = 2;
    EXPECT_THROW((void)Preview(state, p), Rejected);
    EXPECT_EQ(plan.candidate().tables().assignments[2].assigned, 3u);
    EXPECT_EQ(state.tables().assignments[0].assigned, 1u);
}

TEST(Change, SparsePreviewOwnsBytesAndRejectsDuplicateKeys) {
    std::vector<Sample> rows(4096);
    for (Id i = 0; i < rows.size(); ++i) {
        rows[i].ref = {{1, i}, 0};
    }
    Dataset base(Snapshot({{1, 0}}, rows, 128));
    std::string value = "new path";
    Sample replacement{.ref = {{1, 8}, 1}, .locator = value};
    Write writes[]{{replacement.ref.key, 0, replacement}, {replacement.ref.key, 0, replacement}};
    Proposal p{1, {1, 0}, {{1, 1}, {{1, 0}}}, writes};
    EXPECT_THROW((void)Preview(base, p), Rejected);
    p.writes = {writes, 1};
    Preview plan(base, p);
    value[0] = 'X';
    EXPECT_EQ(plan.copies().copied_rows, 128u);
    EXPECT_EQ(plan.candidate().snapshot().at(8).locator, "new path");
}

TEST(Change, IdenticalPayloadStillRequiresCurrentDocumentHeads) {
    const Document docs[]{{{7, 4}, 2}};
    const Sample row{.ref = {{1, 1}, 1}, .documents = docs};
    const Dataset base(Snapshot({{1, 1}}, {&row, 1}));
    Version head{7, 3};
    const Write write{row.ref.key, 1, row, {&head, 1}};
    const Proposal request{8, {1, 1}, {{1, 2}, {{1, 1}}}, {&write, 1}};
    try {
        (void)Preview(base, request);
        FAIL() << "A stale head must be rejected before eliminating a no-op";
    } catch (const Rejected &error) {
        EXPECT_EQ(error.reason, Rejection::document);
        EXPECT_EQ(error.key, row.ref.key);
    }
    head = docs[0].head;
    const Preview current(base, request);
    EXPECT_EQ(current.candidate().snapshot().version(), base.snapshot().version());
}

} // namespace didpix::data
