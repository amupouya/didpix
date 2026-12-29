#include <didpix/apps/review/scope.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

TEST(Scope, EligibilityIsExplicit) {
    std::vector<Sample> rows;
    for (unsigned i = 0; i < 8; ++i) {
        rows.push_back({{{4, i}, 7}, 2, 1, Partition::train, true});
    }
    rows[1].partition = Partition::validation;
    rows[2].partition = Partition::test;
    rows[3].allowed = false;
    rows[4].locked = true;
    rows[5].approved = true;
    rows[6].quarantined = true;
    rows[7].partition = Partition::unknown;
    Scope scope({4, 9}, rows);
    EXPECT_EQ(scope.eligible(), 1u);
    EXPECT_EQ(scope.members()[3].exclusion, Exclusion::access);
    EXPECT_THROW((void)scope.index({{4, 1}, 6}), std::invalid_argument);
    EXPECT_THROW((void)Scope({3, 9}, rows), std::invalid_argument);
}

TEST(Scope, ConfirmedBurstsRemainExpandable) {
    Sample rows[]{{{{1, 3}, 1}, 2, 4, Partition::train, true},
                  {{{1, 1}, 1}, 2, 4, Partition::train, true},
                  {{{1, 2}, 1}, 2, 4, Partition::train, true}};
    data::Group burst{data::Relation::video, 5, 8};
    data::Membership links[]{
        {burst, rows[0].ref, 1}, {burst, rows[1].ref, 2}, {burst, rows[2].ref, 3, false}};
    Scope scope({1, 3}, rows, links);
    EXPECT_EQ(scope.expand(rows[0].ref), (std::vector<data::Ref>{rows[1].ref, rows[0].ref}));
    EXPECT_EQ(scope.expand(rows[2].ref).size(), 1u);
}

} // namespace didpix::apps::review
