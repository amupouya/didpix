#include <didpix/data/snapshot.hpp>
#include <map>
#include <gtest/gtest.h>
#include <array>

namespace didpix::data {

TEST(Snapshot, OrdersAndPinsBoundedPages) {
    Sample rows[]{
        {.ref = {{5, 9}, 0}, .locator = "end"}, {{{5, 0}, 0}}, {{{5, 7}, 1}}, {{{5, 3}, 4}}};
    Snapshot s({{5, 1}}, rows, 2);
    auto first = s.page(2);
    ASSERT_EQ(first.rows.size(), 2u);
    EXPECT_EQ(first.rows[1].ref.key.id, 3u);
    EXPECT_EQ(s.lower_bound({5, 4}), 2u);
    auto second = s.page(2, Projection::full, first.next);
    EXPECT_EQ(second.rows.back().locator, "end");
    EXPECT_FALSE(second.next);
    EXPECT_THROW((void)s.page(1, Projection::identity, first.next), std::invalid_argument);
    EXPECT_THROW((void)s.page(0), std::invalid_argument);
    EXPECT_EQ(s.page(3, Projection::identity).owners.size(), 0u);
    auto old = Snapshot({{5, 1}}, rows).page(4);
    EXPECT_EQ(old.rows.back().locator, "end");
    EXPECT_THROW((void)s.at(4), std::out_of_range);
}

TEST(Snapshot, NoFalseAbsenceOrDuplicateAcrossBlocks) {
    Sample rows[]{{{{5, 1}, 2}}, {{{5, 1}, 3}}};
    EXPECT_THROW(Snapshot({{5, 0}}, rows, 1), std::invalid_argument);
    Snapshot partial({.version = {5, 0}, .complete = false}, {});
    EXPECT_EQ(partial.lookup(std::array{Key{5, 1}})[0].state, Presence::unknown);
    EXPECT_TRUE(partial.page(5).rows.empty());
    EXPECT_THROW((void)partial.find({1, 1}), std::invalid_argument);
    EXPECT_THROW(Snapshot((Manifest{{5, 2}, {{5, 2}}}), {}), std::invalid_argument);
}

TEST(Snapshot, SparsePatchSharesUntouchedOwnersAndRejectsStaleCursor) {
    std::vector<Sample> rows(4096);
    for (Id i = 0; i < rows.size(); ++i) {
        rows[i].ref = {{2, 2 * i}, 0};
    }
    Snapshot s({{2, 3}}, rows, 128);
    Patch edits[]{{{2, 0}, {}}, {{2, 1}, Sample{{{2, 1}, 1}}}, {{2, 2}, Sample{{{2, 2}, 1}}}};
    CopyStats stats;
    auto derived = s.derive({{2, 4}, {{2, 3}}}, edits, stats);
    EXPECT_EQ(stats.shared, 31u);
    EXPECT_EQ(stats.copied_rows, 128u);
    EXPECT_EQ(s.at(0).ref.key.id, 0u);
    EXPECT_EQ(derived.at(0).ref.key.id, 1u);
    EXPECT_EQ(derived.find({2, 2})->ref.revision, 1u);
    EXPECT_EQ(derived.find({2, 300}), s.find({2, 300}));
    EXPECT_THROW((void)derived.page(1, Projection::full, s.page(1).next), std::invalid_argument);
    EXPECT_THROW((void)s.derive({{2, 4}, {{2, 3}}}, edits, stats, {.bytes = 1}), std::length_error);
    EXPECT_EQ(s.size(), 4096u);
}

TEST(Snapshot, SortedBatchesAreAdoptedWithoutPayloadCopies) {
    Sample rows[]{{{{4, 0}, 2}}, {{{4, 5}, 1}}};
    Samples batches[]{Samples({rows, 1}), Samples({rows + 1, 1})};
    auto s = Snapshot::from_blocks({{4, 2}}, batches);
    EXPECT_EQ(s.find({4, 5}), batches[1].find({4, 5}));
    std::swap(batches[0], batches[1]);
    EXPECT_THROW((void)Snapshot::from_blocks({{4, 2}}, batches), std::invalid_argument);
}

} // namespace didpix::data

namespace didpix::data {

TEST(Snapshot, MultiBlockMergeAgainstOrderedMap) {
    std::map<Id, Id> expected;
    std::vector<Sample> input;
    for (Id i = 0; i < 513; i += 2) {
        input.push_back({{{5, i}, 1}});
        expected[i] = 1;
    }
    Snapshot base({{5, 3}}, input, 13);
    std::vector<Patch> edits;
    for (Id i = 0; i < 540; i += 3) {
        if (expected.contains(i) && i % 4 == 0) {
            expected.erase(i);
            edits.push_back({{5, i}, {}});
        } else {
            expected[i] = 2;
            edits.push_back({{5, i}, Sample{{{5, i}, 2}}});
        }
    }
    CopyStats stats;
    auto s = base.derive({{5, 4}, {{5, 3}}}, edits, stats);
    ASSERT_EQ(s.size(), expected.size());
    std::size_t n = 0;
    for (auto [k, v] : expected) {
        EXPECT_EQ(s.at(n++).ref, (Ref{{5, k}, v}));
    }
    EXPECT_EQ(base.size(), 257u);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)base.derive({{5, 4}, {{5, 3}}}, edits, stats, {.stop = stop.get_token()}),
                 Cancelled);
}

} // namespace didpix::data
