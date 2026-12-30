#include <didpix/apps/evaluator/roster.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Roster, DatasetQualifiedIdsIncludeNegatives) {
    Source a{{{1, 7}, 3}, 4, 8}, b{{{2, 7}, 2}, 5, 9};
    Roster r({1, 1}, eval::Split::test, {b, a});
    EXPECT_EQ(r.id(a.ref), 0u);
    EXPECT_EQ(r.source(1), b);
    EXPECT_EQ(r.samples()[0].source, 8u);
    EXPECT_THROW((void)r.source(2), std::out_of_range);
    EXPECT_THROW((void)r.id({{1, 7}, 2}), std::invalid_argument);
}

TEST(Roster, RevisionChangesDoNotRemoveLeakage) {
    Source a{{{1, 7}, 1}, 0, 0}, b = a;
    ++b.ref.revision;
    Roster r({}, eval::Split::validation, {a});
    EXPECT_TRUE(r.intersects(Roster({}, eval::Split::test, {b})));
    EXPECT_THROW((void)Roster({}, eval::Split::test, {a, b}), std::invalid_argument);
    EXPECT_THROW((void)Roster({}, eval::Split::test, {a}, {.bytes = 0}), std::length_error);
}

} // namespace didpix::apps::evaluator
