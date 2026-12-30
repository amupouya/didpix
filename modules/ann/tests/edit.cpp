#include <didpix/ann/edit.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::ann {

namespace {

constexpr EditLimits limits{{1, 16, 16, 128, 8}, 100, 100, 1 << 20};

auto schema() {
    return std::make_shared<const Schema>(1, std::vector<Class>{{1, "cat"}, {2, "dog"}});
}

Record row(ObjectId id, std::uint64_t version = 0, ClassId label = 1) {
    return Record{Object{{id, version}, 42, 1, {{label}}}};
}

TEST(Edit, SelectedBatchIsAtomicAndReversible) {
    auto first = row(1);
    first.review.emplace(first.object.key);
    first.review->record({{1, 0}, 1, 1, Role::annotator, 0, Verdict::submit, "ready", ""});
    first.review->record({{1, 0}, 2, 2, Role::reviewer, 1, Verdict::approve, "ok", ""});
    Document d(schema(), 7, limits, {first, row(2), row(3), row(4), row(5)});
    Batch batch{7, "correct", {{1, 0, row(1, 1, 2)}, {5, 0, row(5, 1, 2)}, {3, 0, row(3, 1, 2)}}};
    auto edit = d.preview(batch);
    EXPECT_EQ(d.head(), 7u);
    EXPECT_EQ(edit.changes()[1].id, 3u);
    EXPECT_TRUE(d.find(1)->review->approved({1, 0}));
    d.publish(edit, 7);
    EXPECT_EQ(d.find(1)->review->stage(), Stage::draft);
    EXPECT_EQ(d.find(1)->review->events().size(), 2u);
    for (auto id : {1u, 2u, 3u, 4u, 5u}) {
        EXPECT_EQ(d.find(id)->object.labels[0].id, id % 2 ? 2u : 1u);
    }
    EXPECT_THROW(d.publish(edit, 8), Conflict);
    d.publish(edit, 8, Direction::undo);
    EXPECT_TRUE(d.find(1)->review->approved({1, 0}));
    EXPECT_EQ(d.find(5)->object.labels[0].id, 1u);
}

TEST(Edit, RefusesStaleLockedLossAndInvalidLastRow) {
    auto locked = row(3);
    locked.locked = true;
    Document d(schema(), 7, limits, {row(1), row(2), locked});
    EXPECT_THROW((void)d.preview({7, "delete", {{1, 0, {}}}}), std::invalid_argument);
    EXPECT_THROW((void)d.preview({7, "stale", {{1, 8, row(1, 9)}}}), Conflict);
    EXPECT_THROW((void)d.preview({7, "locked", {{3, 0, row(3, 1)}}}), std::invalid_argument);
    EXPECT_THROW((void)d.preview({7, "bad", {{1, 0, row(1, 1)}, {2, 0, row(2, 1, 8)}}}),
                 std::invalid_argument);
    EXPECT_EQ(d.find(1)->object.key.version, 0u);
    EXPECT_EQ(d.head(), 7u);
}

TEST(Edit, LinkAndUnlinkBeforeDeletion) {
    auto a = row(1, 1);
    a.links.push_back({1, 2, RelationKind::part});
    Document d(schema(), 1, limits, {row(1), row(2)});
    d.publish(d.preview({1, "link", {{1, 0, a}}}), 1);
    EXPECT_THROW((void)d.preview({2, "delete", {{2, 0, {}, true}}}), std::invalid_argument);
    auto remove = d.preview({2, "unlink and remove", {{1, 1, row(1, 2)}, {2, 0, {}, true}}});
    d.publish(remove, 2);
    EXPECT_EQ(d.find(2), nullptr);
    d.publish(remove, 3, Direction::undo);
    EXPECT_EQ(d.find(1)->links.front().to, 2u);
    EXPECT_NE(d.find(2), nullptr);
}

Batch first_answer() {
    Context c{42, 3, 5, 1, 6, 7, 8, 9};
    auto p = std::make_shared<const Proposal>(Candidate{8, 9, c, .75, "new"});
    return {2, "accept", {{7, {}, row(7)}}, {{8, c, {Disposition::accepted, 2, 3, "ok"}, 7, p}}};
}

TEST(Edit, FirstAnswerPreservesInboxAndRestoresAbsence) {
    Document doc(schema(), 2, limits);
    auto batch = first_answer();
    auto edit = doc.preview(batch);
    ASSERT_EQ(edit.answers().size(), 1u);
    EXPECT_FALSE(edit.answers()[0].before);
    EXPECT_THROW((void)doc.proposal(8), std::out_of_range);
    doc.publish(edit, 2);
    EXPECT_EQ(doc.proposal(8).state(), Disposition::accepted);
    EXPECT_EQ(&doc.proposal(8).candidate(), &batch.answers.front().incoming->candidate());
    EXPECT_EQ(batch.answers.front().incoming->state(), Disposition::suggested);
    doc.publish(edit, 3, Direction::undo);
    EXPECT_THROW((void)doc.proposal(8), std::out_of_range);
    EXPECT_FALSE(doc.find(7));
    doc.publish(edit, 4, Direction::redo);
    EXPECT_EQ(doc.proposal(8).history().front().result, doc.find(7)->object.key);
}

TEST(Edit, FailedFirstAnswerLeavesNoTrace) {
    auto locked = row(1);
    locked.locked = true;
    Document doc(schema(), 2, limits, {locked}, {}, {{{42, {2}}, Examination::negative}});
    auto batch = first_answer();
    auto &a = batch.answers[0];
    const auto original = a.incoming;
    a.incoming.reset();
    EXPECT_THROW((void)doc.preview(batch), std::out_of_range);
    a.incoming = original;
    a.proposal = 9;
    EXPECT_THROW((void)doc.preview(batch), std::invalid_argument);
    a.proposal = 8;
    a.incoming = std::make_shared<const Proposal>(
        original->decide(a.current, {Disposition::deferred, 2, 2, "wait"}));
    EXPECT_THROW((void)doc.preview(batch), std::invalid_argument);
    a.incoming = original;
    batch.changes.push_back({1, 0, row(1, 1)});
    EXPECT_THROW((void)doc.preview(batch), std::invalid_argument);
    batch.changes.pop_back();
    batch.changes.front().replacement = row(7, 0, 2);
    EXPECT_THROW((void)doc.preview(batch), std::invalid_argument);
    EXPECT_EQ(doc.head(), 2u);
    EXPECT_FALSE(doc.find(7));
    EXPECT_THROW((void)doc.proposal(8), std::out_of_range);
}

TEST(Edit, NewProposalCapacityAndRevisionAreRechecked) {
    auto small = limits;
    small.records = 1;
    Document doc(schema(), 2, small);
    auto batch = first_answer();
    auto edit = doc.preview(batch);
    batch.changes.clear();
    auto &a = batch.answers.front();
    a.result.reset();
    a.decision.state = Disposition::rejected;
    doc.publish(doc.preview(batch), 2);
    EXPECT_THROW(doc.publish(edit, 3), Conflict);
    batch.head = 3;
    EXPECT_THROW((void)doc.preview(batch), Conflict);
    doc.publish(doc.preview({3, "create", {{7, {}, row(7)}}}), 3);
    batch.head = 4;
    a.proposal = 12;
    a.incoming = std::make_shared<const Proposal>(Candidate{12, 9, a.current, .5, "other"});
    EXPECT_THROW((void)doc.preview(batch), std::length_error);
    EXPECT_EQ(doc.proposal(8).state(), Disposition::rejected);
}

TEST(Edit, RedoCannotStealAnotherDecisionsSlot) {
    auto cap = limits;
    cap.records = 1;
    Document doc(schema(), 2, cap);
    auto batch = first_answer();
    auto edit = doc.preview(batch);
    doc.publish(edit, 2);
    doc.publish(edit, 3, Direction::undo);
    Context c = batch.answers[0].current;
    auto other = std::make_shared<const Proposal>(Candidate{9, 10, c, .75, "another"});
    doc.publish(
        doc.preview({4, "skip", {}, {{9, c, {Disposition::deferred, 2, 4, "later"}, {}, other}}}),
        4);
    EXPECT_THROW(doc.publish(edit, 5, Direction::redo), std::length_error);
    EXPECT_EQ(doc.head(), 5u);
    EXPECT_FALSE(doc.find(7));
    EXPECT_THROW((void)doc.proposal(8), std::out_of_range);
    EXPECT_EQ(doc.proposal(9).state(), Disposition::deferred);
}

TEST(Edit, NegativeScopeAndStaleGroupedAcceptance) {
    Coverage protected_area{{42, {2}}, Examination::negative};
    Context c{42, 3, 5, 1, 6, 7, 8, 9};
    Proposal p({8, 9, c, .75, "new"});
    Document d(schema(), 2, limits, {}, {p}, {protected_area});
    Batch batch{
        2, "accept", {{7, {}, row(7, 0, 2)}}, {{8, c, {Disposition::accepted, 2, 3, "ok"}, 7}}};
    EXPECT_THROW((void)d.preview(batch), std::invalid_argument);
    batch.changes[0].replacement = row(7);
    ++batch.answers[0].current.generation;
    EXPECT_THROW((void)d.preview(batch), std::invalid_argument);
    EXPECT_EQ(d.proposal(8).state(), Disposition::suggested);
    batch.answers[0].current = c;
    auto edit = d.preview(batch);
    d.publish(edit, 2);
    EXPECT_EQ(d.proposal(8).history()[0].result, d.find(7)->object.key);
    EXPECT_EQ(d.find(7)->review->stage(), Stage::draft);
    d.publish(edit, 3, Direction::undo);
    EXPECT_EQ(d.proposal(8).state(), Disposition::suggested);
    EXPECT_EQ(d.find(7), nullptr);
}

TEST(Edit, SparseStrokeAndComponentCorrespondence) {
    const mask::Shape size{4096, 4096};
    std::map<ObjectId, mask::Tiles> masks;
    masks.emplace(1, mask::Tiles(size, {128, 128}));
    Document d(schema(), 0, limits, {row(1)}, {}, {}, std::move(masks));
    mask::Runs ink(size, {{0, 2, 127, 129}});
    Batch batch{0, "paint", {{1, 0, row(1, 1)}}};
    EXPECT_THROW((void)d.paint(batch, 1, ink, mask::Ink::paint, {1, 2}), std::length_error);
    auto edit = d.paint(batch, 1, ink, mask::Ink::paint, {2, 2});
    EXPECT_EQ(edit.stroke()->patch.changes.size(), 2u);
    EXPECT_LT(edit.bytes(), 16384u);
    d.publish(edit, 0);
    EXPECT_TRUE(d.mask(1).occupied({127, 2}));
    EXPECT_TRUE(d.mask(1).occupied({128, 2}));
    d.publish(edit, 1, Direction::undo);
    EXPECT_EQ(d.mask(1).size(), 0u);
    Region r{mask::Runs(size, {{0, 0, 0, 1}, {0, 0, 3, 5}})};
    auto groups = split(r, mask::Connectivity::four, {10, 10});
    EXPECT_EQ(groups.groups().size(), 2u);
    EXPECT_EQ(merge({groups.select(1, 2)}, {groups.select(2, 2)}, 2), r.cells);
}

TEST(Edit, DuplicatingAndMovingPreservesOriginalCoordinates) {
    auto before = row(1);
    const Space s{7};
    before.shapes.emplace_back(Attachment{10, {1, 0}, 0, s, Line{{.25, 1.25}, {3.25, 2.25}}},
                               ShapeSource{s});
    Document d(schema(), 5, limits, {before});
    auto moved = row(1, 1);
    moved.shapes.emplace_back(Attachment{10, {1, 1}, 1, s, Line{{1.25, 1.25}, {4.25, 2.25}}},
                              ShapeSource{s});
    Record copy{clone(before.object, 2)};
    copy.shapes.emplace_back(Attachment{11, {2, 0}, 0, s, before.shapes.front().get().geometry},
                             ShapeSource{s});
    const auto edit = d.preview({5, "move and duplicate", {{1, 0, moved}, {2, {}, copy}}});
    const auto &diff = edit.changes()[0];
    EXPECT_EQ(diff.before->shapes.front().extent()->x1, .25);
    EXPECT_EQ(diff.after->shapes.front().extent()->x2, 4.25);
    d.publish(edit, 5);
    EXPECT_EQ(d.find(2)->object.source, before.object.key);
    EXPECT_EQ(d.find(2)->shapes.front().extent()->x1, .25);
    EXPECT_THROW((void)d.preview({6, "loss", {{1, 1, row(1, 2)}}}), std::invalid_argument);
}

TEST(Edit, SecondTileFailureCannotPublishTheFirstTileOrOtherRecords) {
    std::map<ObjectId, mask::Tiles> masks;
    const mask::Shape grid{8, 1};
    masks.emplace(1, mask::Tiles(grid, {4, 1}, {{{1, 0}, mask::Runs({4, 1}, {{0, 0, 3, 4}})}}));
    Document d(schema(), 0, limits, {row(1), row(2)}, {}, {}, std::move(masks));
    auto change = d.paint({0, "paint", {{1, 0, row(1, 1)}, {2, 0, row(2, 1, 2)}}}, 1,
                          mask::Runs(grid, {{0, 0, 3, 5}}), mask::Ink::paint, {2, 2});
    EXPECT_THROW(d.publish(change, 0), std::length_error);
    EXPECT_EQ(d.head(), 0u);
    EXPECT_FALSE(d.mask(1).occupied({3, 0}));
    EXPECT_TRUE(d.mask(1).occupied({7, 0}));
    EXPECT_EQ(d.find(2)->object.labels.front().id, 1u);
}

} // namespace

} // namespace didpix::ann
