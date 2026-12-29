#include <didpix/apps/splitter/balance.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterBalance, CountWholeGroupsAndUndoEveryLabel) {
    data::Ref a{{1, 1}, 1}, b{{1, 2}, 1}, c{{1, 3}, 1};
    data::Assignment rows[] = {{c}, {b}, {a}};
    data::Membership facts[] = {{{}, a, 1}, {{}, b, 2}};
    data::Relation hard[] = {data::Relation::video};
    data::Partition parts[] = {{7}, {9}};
    auto seed = locks(rows, facts, nullptr, {parts, hard});
    Weight weights[] = {{9, 1}, {7, 1}};
    data::Support support[] = {{a, 2, 1}, {b, 2, 2}, {a, 3, 1}, {c, 2, 1}};
    data::Quota quotas[] = {{7, 2, 3, 3}, {9, 2, 0, 2}};
    Balance scores(seed, targets(3, weights), support, quotas);
    EXPECT_EQ(scores.rarity(0), 1u);
    EXPECT_EQ(scores.rarity(1), 4u);
    EXPECT_FALSE(scores.gain(0, 1));
    EXPECT_EQ(scores.gain(0, 0)->quota, 3);
    EXPECT_DOUBLE_EQ(scores.gain(0, 0)->balance, 0.1875);
    scores.place(0, 0);
    EXPECT_TRUE(scores.satisfied());
    EXPECT_FALSE(scores.gain(1, 0));
    EXPECT_THROW(scores.place(0, 1), std::logic_error);
    scores.undo(0);
    EXPECT_FALSE(scores.satisfied());
    EXPECT_TRUE(scores.gain(1, 0));
    EXPECT_THROW(scores.undo(0), std::logic_error);
}

TEST(SplitterBalance, AbsentClassAndOverflowRemainVisible) {
    data::Ref a{{1, 1}, 1};
    data::Assignment rows[] = {{a}};
    data::Partition parts[] = {{0}};
    auto seed = locks(rows, {}, nullptr, {parts});
    Target t[] = {{0, 1, 1}};
    data::Quota q[] = {{0, 999, 1, 4}};
    Balance missing(seed, t, {}, q);
    missing.place(0, 0);
    EXPECT_FALSE(missing.satisfied());
    data::Support repeated[] = {{a, 1, UINT64_MAX}, {a, 1, 1}};
    EXPECT_THROW((void)Balance(seed, t, repeated, {}), std::overflow_error);
    EXPECT_THROW((void)Balance(seed, t, {}, q, {.bytes = 1}), std::length_error);
}
} // namespace didpix::apps::splitter
