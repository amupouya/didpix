#include <didpix/apps/splitter/time.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterTime, LinkedIntervalsBridgeIntermediateSweepsAndRespectExactGap) {
    data::Assignment rows[] = {{{{1, 0}, 0}, {}, {}, false, false, data::Window{0, 2}, 1},
                               {{{1, 1}, 0}, {}, {}, false, false, data::Window{9, 10}, 1},
                               {{{1, 2}, 0}, {}, {}, false, false, data::Window{4, 5}, 1},
                               {{{1, 3}, 0}, {}, {}, false, false, data::Window{12, 14}, 1}};
    data::Membership facts[] = {{{}, rows[0].member, 1}, {{}, rows[1].member, 2}};
    data::Relation hard[] = {data::Relation::video};
    data::Partition parts[] = {{0}, {1}};
    auto seed = locks(rows, facts, nullptr, {parts, hard});
    auto result = timeline(seed, 2);
    ASSERT_EQ(result.moments.size(), 3u);
    EXPECT_EQ(result.moments[0].span, (data::Window{0, 10}));
    EXPECT_EQ(result.moments[1].block, 0u);
    EXPECT_EQ(result.moments[2].block, 1u);
    EXPECT_EQ(timeline(seed, 3).moments[2].block, 0u);
}

TEST(SplitterTime, ExtremeClockRangeAndMissingEvidence) {
    data::Assignment rows[] = {
        {{{1, 0}, 0}, {}, {}, false, false, data::Window{INT64_MIN, INT64_MIN + 1}, 0},
        {{{1, 1}, 0}, {}, {}, false, false, data::Window{INT64_MAX - 1, INT64_MAX}, 0}};
    data::Partition parts[] = {{0}, {1}};
    EXPECT_EQ(timeline(locks(rows, {}, nullptr, {parts}), UINT64_MAX - 2).moments[1].block, 1u);
    rows[1].timebase = 1;
    auto result = timeline(locks(rows, {}, nullptr, {parts}));
    EXPECT_EQ(result.unknown, rows[1].member);
    EXPECT_TRUE(result.moments.empty());
    rows[0].interval.reset();
    EXPECT_EQ(timeline(locks(rows, {}, nullptr, {parts})).unknown, rows[0].member);
}
} // namespace didpix::apps::splitter
