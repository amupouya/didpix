#include <didpix/data/stats.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::data {

TEST(Stats, UnequalBatchesAndExplicitEdges) {
    Scale scale{{1, 0}, 0, {1, 2, 4, 6}};
    Histogram a(scale), b(scale);
    Measure x[]{{1}, {2}, {3}, {4}, {NAN}, {0, Status::missing}};
    EXPECT_FALSE(a.mean());
    a.add({x, 1});
    EXPECT_FALSE(a.variance(true));
    b.add({x + 1, 5});
    a.merge(b);
    EXPECT_EQ(a.mean(), 2.5);
    EXPECT_EQ(a.variance(), 1.25);
    EXPECT_EQ(a.count(Status::invalid), 1u);
    EXPECT_EQ(a.bins()[0], 1u);
    EXPECT_EQ(a.bins()[1], 2u);
    EXPECT_EQ(a.bins()[2], 1u);
    auto d = compare(b, a);
    EXPECT_FALSE(d[0].relative);
    Measure extra[]{{0}, {6}, {7}};
    a.add(extra);
    EXPECT_EQ(a.below(), 1u);
    EXPECT_EQ(a.above(), 1u);
    EXPECT_EQ(a.bins()[2], 2u);
    scale.unit = 1;
    EXPECT_THROW(a.merge(Histogram(scale)), std::invalid_argument);
}

TEST(Stats, MultiLabelAndMultiView) {
    Document docs[]{{{1, 1}, 2}};
    Label labels[]{{{1, {3, 1}}, 8}, {{1, {3, 1}}, 9}};
    Slot views[]{{1}, {2}};
    Sample rows[]{{.ref = {{1, 1}, 1},
                   .slots = views,
                   .documents = docs,
                   .labels = labels,
                   .labels_complete = true}};
    Snapshot s({{1, 1}}, rows);
    Subject a{rows[0].ref};
    auto r = summarize(s, Selection(s.version(), Level::sample, {&a, 1}));
    EXPECT_EQ(r.objects, 1u);
    EXPECT_EQ(r.occurrences, 2u);
    EXPECT_EQ(r.observations, 2u);
    EXPECT_EQ(r.classes.size(), 2u);
}

TEST(Stats, OverflowLeavesAccumulatorIntact) {
    Histogram a({{}, 0, {0, 1}});
    Measure x{1};
    a.add({&x, 1});
    for (int i = 0; i < 63; i++) {
        a.merge(a);
    }
    EXPECT_THROW(a.merge(a), std::overflow_error);
    EXPECT_EQ(a.count(), Id{1} << 63);
}

TEST(Stats, MissingGroupAndBoundedExamples) {
    Subject rows[]{{{{1, 1}, 0}}, {{{1, 2}, 0}}, {{{1, 3}, 0}}};
    Selection s({1, 3}, Level::sample, rows);
    Cell groups[]{{rows[0], Id{7}}, {rows[1], Id{7}}};
    Cell values[]{{rows[0], 2.0}};
    auto result = slice(s, {{2, 1}, 0, {1, 3}, 2, groups}, {{3, 1}, 1, {1, 3}, 4, values},
                        {{3, 1}, 1, {0, 2}}, 1);
    EXPECT_EQ(result.unknown, 1u);
    ASSERT_EQ(result.groups.size(), 1u);
    EXPECT_EQ(result.groups[0].values.count(Status::missing), 1u);
    EXPECT_EQ(result.groups[0].examples.size(), 1u);
}

} // namespace didpix::data

namespace didpix::data {

TEST(Stats, RejectsStaleObjectFocusAndPreservesUnknownDenominators) {
    Document doc{{5, 2}, 1};
    Label label{{5, {1, 2}}, 4};
    Sample r{
        .ref = {{1, 8}, 2}, .documents = {&doc, 1}, .labels = {&label, 1}, .labels_complete = true};
    Snapshot s({{1, 8}}, {&r, 1});
    Subject old{r.ref, Focus{5, {1, 1}}};
    Selection stale(s.version(), Level::object, {&old, 1});
    EXPECT_THROW((void)summarize(s, stale), std::invalid_argument);
    Histogram a({{}, 0, {0, 1}});
    EXPECT_FALSE(a.mean());
    EXPECT_FALSE(a.variance());
    std::stop_source stop;
    stop.request_stop();
    Measure batch[]{{3}, {4}};
    EXPECT_THROW(a.add(batch, {.stop = stop.get_token()}), Cancelled);
    EXPECT_EQ(a.count(), 0u);
}

} // namespace didpix::data
