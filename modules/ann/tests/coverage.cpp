#include <didpix/ann/coverage.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::ann {

TEST(Coverage, NoImplicitNegatives) {
    Schema s(1, {{1, "bird"}});
    for (auto state : {Examination::unseen, Examination::partial, Examination::complete}) {
        for (auto file : {LabelFile::missing, LabelFile::empty, LabelFile::present}) {
            Coverage c{{0}, state, file};
            EXPECT_FALSE(assess(c, s, {}, true).eligible());
            EXPECT_EQ(confirm_negative(c, s, {}, true).file, file);
            EXPECT_EQ(c.state, state);
            EXPECT_THROW((void)confirm_negative(c, s, {}, false), std::invalid_argument);
        }
    }
}

TEST(Coverage, ScopeAndConflictingEvidence) {
    Schema s(1, {{1, "bird"}, {2, "dog"}});
    Coverage c{{8, {1}, 7, 9, Interval{-1, 5}}, Examination::negative};
    Fact facts[]{
        {7, 1, 1, Intersection::yes}, {8, 2, 2, Intersection::yes}, {8, 1, 0, Intersection::none}};
    EXPECT_TRUE(assess(c, s, facts, true).eligible());
    facts[2].overlap = Intersection::unknown;
    EXPECT_EQ(assess(c, s, facts, true).reason, Exclusion::incomplete);
    facts[2].overlap = Intersection::yes;
    for (auto kind : {FactKind::positive, FactKind::ignore, FactKind::crowd, FactKind::uncertain}) {
        facts[2].kind = kind;
        EXPECT_EQ(assess(c, s, facts, true).witness, 0u);
        EXPECT_THROW((void)confirm_negative(c, s, facts, true), std::invalid_argument);
    }
    c.scope.time = Interval{5, 5};
    EXPECT_THROW((void)assess(c, s, {}, true), std::invalid_argument);
}

} // namespace didpix::ann
