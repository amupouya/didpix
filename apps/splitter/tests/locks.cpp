#include <didpix/apps/splitter/locks.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterLocks, NewFrameInheritsTrainingButCannotEnterAClosedHoldout) {
    data::Ref a{{7, 1}, 2}, b{{7, 2}, 1};
    data::Assignment rows[] = {{b, {}, 9}, {a, 0, {}}};
    data::Partition parts[] = {{0}, {9, true}};
    data::Membership facts[] = {{{}, a, 1}, {{}, b, 2}};
    data::Relation hard[] = {data::Relation::video};
    auto initial = locks(rows, facts, nullptr, {parts, hard});
    EXPECT_EQ(initial.rows[0].assigned, 0u);
    EXPECT_TRUE(initial.rows[0].fixed);
    EXPECT_FALSE(initial.rows[1].assigned);
    EXPECT_TRUE(initial.check.eligible(b, 0));
    EXPECT_FALSE(initial.check.eligible(b, 9));
    EXPECT_FALSE(rows[1].fixed);
    rows[1].previous = 9;
    auto conflict = locks(rows, facts, nullptr, {parts, hard}, false);
    EXPECT_FALSE(conflict.check.eligible(b, 0));
    EXPECT_FALSE(conflict.check.eligible(b, 9));
    EXPECT_EQ(conflict.rows[0].assigned, 9u);
    EXPECT_FALSE(conflict.rows[1].assigned);
    EXPECT_TRUE(conflict.check.components().path(a, b));
}

TEST(SplitterLocks, RebalancingReleasesOnlyMovableRows) {
    data::Assignment rows[] = {
        {{{7, 1}, 1}, 0, {}}, {{{7, 2}, 1}, 0, {}, true}, {{{7, 3}, 1}, 1, {}}};
    data::Partition parts[] = {{0}, {1, true}, {2}};
    auto seed = locks(rows, {}, nullptr, {parts}, false);
    EXPECT_TRUE(seed.check.eligible(rows[0].member, 2));
    EXPECT_FALSE(seed.check.eligible(rows[1].member, 2));
    EXPECT_FALSE(seed.check.eligible(rows[2].member, 2));
    EXPECT_TRUE(seed.check.eligible(rows[2].member, 1));
    EXPECT_THROW((void)locks(rows, {}, nullptr, {parts}, true, {.bytes = 1}), std::length_error);
}
} // namespace didpix::apps::splitter
