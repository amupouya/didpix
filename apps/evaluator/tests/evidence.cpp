#include <didpix/apps/evaluator/evidence.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Evidence, FreezeOtherSideIncludingEmptyImages) {
    data::Ref a{{1, 4}, 1}, b{{1, 5}, 1};
    Roster r({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}});
    Object o{a, 1, 7, geo::XYXY{0, 0, 2, 2}};
    Predictions p{{1, 1}, {a, b}, {{o, .7}}};
    Labels t{{2, 1}, {b, a}, {{o}}};
    Evidence e(r, {{}, {7}}, p, t);
    p.rows.clear();
    EXPECT_EQ(e.similarity(0, 0), 1);
    auto next = e.relabel({{2, 2}, {a, b}, {}});
    EXPECT_EQ(&next.model(), &e.model());
    EXPECT_TRUE(next.references().empty());
    EXPECT_THROW((void)e.repredict(p), std::invalid_argument);
    t.coverage.pop_back();
    EXPECT_THROW((void)Evidence(r, {{}, {7}}, p, t), std::invalid_argument);
}

TEST(Evidence, RejectBadGeometryWithoutCandidates) {
    data::Ref a{{1, 4}, 1};
    Roster r({}, eval::Split::test, {{a, 1, 1}});
    Predictions p{{1, 1}, {a}, {{{a, 1, 7, geo::XYXY{0, 0, 0, 2}}, .2}}};
    EXPECT_THROW((void)Evidence(r, {{}, {7}}, p, {{}, {a}, {}}), std::invalid_argument);
    p.rows[0].object.region = geo::XYXY{0, 0, 1, 1};
    p.rows.push_back(p.rows.front());
    EXPECT_THROW((void)Evidence(r, {{}, {7}}, p, {{}, {a}, {}}), std::invalid_argument);
}

} // namespace didpix::apps::evaluator
