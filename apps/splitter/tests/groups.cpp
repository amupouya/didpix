#include <didpix/apps/splitter/groups.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::splitter {

TEST(SplitterGroups, ConfirmedSimilarityChainsThroughSynchronizedViews) {
    using R = data::Relation;
    data::Ref ids[] = {{{1, 0}, 2}, {{1, 1}, 2}, {{1, 2}, 2}, {{1, 3}, 2}, {{1, 4}, 2}};
    data::Group views{R::views, 1, 7}, duplicates{R::duplicate, 2, 7};
    data::Membership evidence[] = {{views, ids[0], 1},
                                   {views, ids[1], 2},
                                   {duplicates, ids[1], 3},
                                   {duplicates, ids[2], 4, true, 0.9},
                                   {duplicates, ids[3], 5, false, 1.0},
                                   {duplicates, ids[4], 6, true, 0.89}};
    R hard[] = {R::views};
    auto links = groups(evidence, hard, 0.9);
    EXPECT_EQ(links.below, 1u);
    EXPECT_TRUE(evidence[5].confirmed);
    data::Components graph(ids, links.facts, links.hard);
    auto path = graph.path(ids[0], ids[2]);
    ASSERT_TRUE(path);
    ASSERT_EQ(path->size(), 2u);
    EXPECT_EQ(path->back().to_evidence, 4u);
    EXPECT_FALSE(graph.path(ids[1], ids[3]));
    EXPECT_FALSE(graph.path(ids[1], ids[4]));
}

TEST(SplitterGroups, RejectContradictionsBeforeApplyingTheThreshold) {
    data::Membership match{{data::Relation::duplicate, 1, 1}, {{9, 1}, 0}, 0, true, 0.2};
    data::Membership evidence[] = {match, match};
    EXPECT_EQ(groups(evidence, {}, 0.3).facts.size(), 1u);
    evidence[1].confirmed = false;
    EXPECT_THROW((void)groups(evidence, {}, 0.3), std::invalid_argument);
    EXPECT_THROW((void)groups({}, {}, 1.01), std::invalid_argument);
}
} // namespace didpix::apps::splitter
