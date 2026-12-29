#include <didpix/apps/explorer/page.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::explorer {

TEST(Page, SparseKeysRetainDatasetAndOwningSnapshot) {
    data::Sample rows[]{{.ref = {{1, 7}, 1}, .locator = "a"},
                        {.ref = {{1, 900}, 2}, .quarantined = true},
                        {.ref = {{1, 90000}, 2}, .locator = "b"}};
    auto p = page(data::Snapshot({{1, 1}}, rows, 1));
    ASSERT_EQ(p.items.size(), 2u);
    EXPECT_EQ(p.at(0).ref.key, (data::Key{1, 7}));
    EXPECT_EQ(p.at(1).ref.key, (data::Key{1, 90000}));
    EXPECT_EQ(p.at(1).locator, "b");
    EXPECT_THROW((void)p.at(2), std::out_of_range);
    EXPECT_TRUE(p.complete);
    data::Sample other{{{2, 7}, 1}};
    auto next = page(data::Snapshot({{2, 1}}, {&other, 1}));
    EXPECT_NE(p.items.front(), next.items.front());
    EXPECT_EQ(page(p.snapshot, {.include_quarantined = true}).items.size(), 3u);
}

TEST(Page, EmptyWindowAdvancesAndRejectsChangedInputs) {
    data::Slot slot{.role = 2, .extent = data::Extent{400, 200}};
    data::Sample rows[]{{{{1, 1}, 1}}, {.ref = {{1, 2}, 1}, .slots = {&slot, 1}}};
    data::Snapshot s({{1, 1}}, rows);
    Query q{.role = 2, .width = {{400, 401}}, .height = {{199, 201}}, .aspect = {{2., 3.}}};
    auto first = page(s, q, 10, {}, {.rows = 1});
    ASSERT_TRUE(first.next);
    EXPECT_EQ(first.unknown, 1u);
    EXPECT_TRUE(first.items.empty());
    auto second = page(s, q, 10, first.next);
    EXPECT_EQ(second.at(0).ref.key.id, 2u);
    EXPECT_THROW((void)page(data::Snapshot({{1, 2}}, rows), q, 1, first.next),
                 std::invalid_argument);
    q.role = 3;
    EXPECT_THROW((void)page(s, q, 1, first.next), std::invalid_argument);
}

TEST(Page, MissingFileAndUnknownCoverageRemainDistinct) {
    data::Document d{{1, 1}, 1};
    data::Coverage c{1, ann::LabelFile::missing, ann::Examination::unseen};
    data::Sample rows[]{{.ref = {{1, 1}, 0}, .documents = {&d, 1}, .coverage = {&c, 1}},
                        {{{1, 2}, 0}}};
    auto result = page(data::Snapshot({{1, 1}}, rows), {.file = ann::LabelFile::missing});
    EXPECT_EQ(result.unknown, 1u);
    EXPECT_EQ(result.items.size(), 1u);
}

TEST(Page, BoundedInvalidAndCancelledRequests) {
    data::Snapshot empty({.version = {1, 1}, .complete = false}, {});
    EXPECT_FALSE(page(empty).complete);
    EXPECT_THROW((void)page(empty, {}, 0), std::invalid_argument);
    EXPECT_THROW((void)page(empty, {.aspect = {{2, 1}}}), std::invalid_argument);
    EXPECT_THROW((void)page(empty, {}, 1, {}, {.bytes = 0}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)page(empty, {}, 1, {}, {.stop = stop.get_token()}), data::Cancelled);
}

} // namespace didpix::apps::explorer
