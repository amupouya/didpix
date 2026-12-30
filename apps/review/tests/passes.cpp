#include <didpix/apps/review/passes.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

TEST(Passes, PreserveMinorityEvenWhenMajorityDisagreesWithReference) {
    ann::Opinion votes[]{{{7, 2}, 1, 1, 3, 11}, {{7, 2}, 2, 2, 4, 12}, {{7, 2}, 3, 3, 3, 13}};
    Passes p({{1, 1}, 2}, {5, 1}, votes, ann::Opinion{{7, 2}, 4, 4, 4, 14});
    EXPECT_TRUE(p.disputed());
    EXPECT_EQ(p.consensus().votes.at(0).count, 2u);
    EXPECT_EQ(p.consensus().agrees_with_reference, false);
    ann::ReviewEvent event{
        {7, 2}, 5, 8, ann::Role::adjudicator, 0, ann::Verdict::adjudicate, "verified", "", {}, 12};
    auto result = p.decide(event, 2);
    EXPECT_EQ(result.originals.size(), 3u);
    EXPECT_EQ(result.selected_pass, 2u);
    EXPECT_THROW((void)p.decide(event, 1), std::invalid_argument);
    event.author = 1;
    EXPECT_THROW((void)p.decide(event, 2), std::invalid_argument);
}

TEST(Passes, AbsenceIsAVoteButDuplicateReviewersAreNot) {
    ann::Opinion votes[]{{{7, 2}, 1, 1, {}, 11}, {{7, 2}, 2, 2, 4, 12}};
    Passes p({}, {}, votes);
    EXPECT_TRUE(p.consensus().tied);
    votes[1].author = 1;
    EXPECT_THROW((void)Passes({}, {}, votes), std::invalid_argument);
}

} // namespace didpix::apps::review
