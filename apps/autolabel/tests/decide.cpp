#include <didpix/apps/autolabel/decide.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
namespace {
constexpr ann::EditLimits limits{{1, 16, 16, 128, 8}, 100, 100, 1 << 20};

Choice answer(uint64_t id, ann::Disposition state = ann::Disposition::accepted) {
    return {{1, 4, id}, {state, 2, 7, "reviewed"}};
}

Inbox saved(Ticket t) {
    Inbox box;
    box.open(t);
    auto r =
        box.receive({t, {test::item(t, 1), test::item(t, 2)}}, test::live(t), ann::Rejections({}));
    EXPECT_EQ(r.admitted.size(), 2u);
    return box;
}
} // namespace

TEST(Decide, CorrectRejectUndoAndRedoRetainBothVersions) {
    auto t = test::ticket();
    auto box = saved(t);
    ann::Document records(test::schema(), 10, limits);
    Document doc{1, 4, records};
    auto correction = answer(1, ann::Disposition::edited);
    correction.correction = box.find({1, 4, 1})->payload()->record();
    correction.correction->object.labels = {{9}};
    auto p =
        preview(box, doc, 10, {correction, answer(2, ann::Disposition::rejected)}, test::live(t));
    ASSERT_TRUE(p.edit());
    EXPECT_FALSE(records.find(1));
    auto stale = t;
    ++stale.pin.epoch;
    EXPECT_THROW(p.apply(doc, test::live(stale)), ann::Conflict);
    p.apply(doc, test::live(t));
    EXPECT_EQ(records.find(1)->object.labels[0].id, 9u);
    EXPECT_EQ(box.find({1, 4, 1})->payload()->record().object.labels[0].id, 7u);
    EXPECT_EQ(records.proposal(2).state(), ann::Disposition::rejected);
    records.publish(*p.edit(), 11, ann::Direction::undo);
    EXPECT_FALSE(records.find(1));
    EXPECT_EQ(disposition(*box.find({1, 4, 1}), records), ann::Disposition::suggested);
    records.publish(*p.edit(), 12, ann::Direction::redo);
    EXPECT_EQ(records.proposal(1).state(), ann::Disposition::edited);
}

TEST(Decide, DeferredResumeAndFailingLastRowAreAtomic) {
    auto t = test::ticket();
    auto box = saved(t);
    ann::Document records(test::schema(), 2, limits);
    Document doc{1, 4, records};
    preview(box, doc, 2, {answer(1, ann::Disposition::deferred)}, test::live(t))
        .apply(doc, test::live(t));
    auto resume = answer(1);
    resume.resume_deferred = true;
    auto bad = preview(box, doc, 3, {resume, answer(3)}, test::live(t));
    EXPECT_FALSE(bad.edit());
    EXPECT_THROW(bad.apply(doc, test::live(t)), ann::Conflict);
    EXPECT_EQ(records.head(), 3u);
    preview(box, doc, 3, {resume}, test::live(t)).apply(doc, test::live(t));
    EXPECT_EQ(records.proposal(1).history().size(), 2u);
}

TEST(Decide, ProtectedNegativeDoesNotChangeDocument) {
    auto t = test::ticket();
    auto box = saved(t);
    ann::Document records(test::schema(), 2, limits, {}, {},
                          {{{42, {7}}, ann::Examination::negative}});
    auto p = preview(box, {1, 4, records}, 2, {answer(1), answer(2)}, test::live(t));
    EXPECT_FALSE(p.edit());
    EXPECT_EQ(records.head(), 2u);
    EXPECT_FALSE(records.find(1));
}
} // namespace didpix::apps::autolabel

namespace didpix::apps::autolabel {
TEST(Decide, StaleCommitAndOpaqueEvidenceNeverCreateRecords) {
    auto t = test::ticket();
    auto box = saved(t);
    ann::Document records(test::schema(), 1, limits);
    Document doc{1, 4, records};
    auto p = preview(box, doc, 1, {answer(1)}, test::live(t));
    auto newer = t;
    ++newer.pin.source.asset.revision;
    EXPECT_THROW(p.apply(doc, test::live(newer)), ann::Conflict);
    t.slot++;
    box.open(t);
    auto opaque = Evidence(t, test::item(t, 3).proposal());
    auto receipt = box.receive({t, {opaque}}, test::live(t), ann::Rejections({}));
    ASSERT_EQ(receipt.admitted.size(), 1u);
    auto conflict = preview(box, doc, 1, {answer(3)}, test::live(t));
    EXPECT_EQ(conflict.conflicts().front().reason, Issue::unresolved);
    EXPECT_EQ(records.head(), 1u);
}

TEST(Decide, PanopticCollisionRollsBackWholeSelection) {
    auto t = test::ticket();
    t.profile = std::make_shared<const Profile>(test::spec(Task::masks), *test::schema());
    auto make_mask = [](uint64_t id) {
        ann::Region region{mask::Runs({4, 2}, {{0, 1, 1, 3}}), ann::MaskKind::panoptic, id};
        return predict::Observation{id,
                                    id + 10,
                                    {id, 0},
                                    ann::Subject::instance,
                                    {{7, .9, 0}},
                                    {{3}, mask::Shape{4, 2}},
                                    {{id, {id, 0}, 0, {3}, std::move(region)}}};
    };
    Inbox box;
    box.open(t);
    auto delivery = propose(t, {make_mask(1), make_mask(2)}, test::live(t));
    ASSERT_EQ(box.receive(std::move(delivery), test::live(t), ann::Rejections({})).admitted.size(),
              2u);
    ann::Document records(test::schema(), 1, limits);
    Document doc{1, 4, records, [](auto &, auto) { return std::vector<ann::Attachment>{}; }};
    auto p = preview(box, doc, 1, {answer(1), answer(2)}, test::live(t));
    ASSERT_FALSE(p.edit());
    EXPECT_FALSE(p.conflicts().empty());
    EXPECT_EQ(records.head(), 1u);
    auto single = preview(box, doc, 1, {answer(1)}, test::live(t));
    ASSERT_TRUE(single.edit());
    single.apply(doc, test::live(t));
    EXPECT_NE(records.find(1), nullptr);
    EXPECT_EQ(records.find(2), nullptr);
}
} // namespace didpix::apps::autolabel
