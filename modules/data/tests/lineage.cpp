#include <didpix/data/lineage.hpp>
#include <gtest/gtest.h>
namespace didpix::data {
TEST(Lineage, DiamondPreservesSlotOrderAndOneRoot) {
    Ref a{{1, 0}, 0}, b{{1, 0}, 1}, c{{1, 2}, 1}, d{{1, 3}, 1};
    Node n[]{{d, Origin::derived, Version{3, 2}},
             {a, Origin::original},
             {b, Origin::derived, Version{2, 1}},
             {c, Origin::derived, Version{2, 1}}};
    Edge edges[]{{d, c, 3, 1}, {d, b, 4, 0}, {c, a, 0, 0}, {b, a, 0, 0}, {d, b, 7, 2}};
    Lineage g(n, edges);
    EXPECT_EQ(g.parents(d).front().input, b);
    EXPECT_EQ(g.trace(d).roots, std::vector<Ref>{a});
    EXPECT_EQ(g.trace(a, Walk::descendants).visited.size(), 4u);
    auto p = g.path(d, a);
    ASSERT_TRUE(p);
    ASSERT_EQ(p->size(), 2u);
    EXPECT_EQ(p->front().input, b);
    EXPECT_FALSE(g.trace(d, Walk::ancestors, {.output = 2}).complete);
    edges[0].ordinal = 0;
    EXPECT_THROW((void)Lineage(n, edges), std::invalid_argument);
}
TEST(Lineage, ExplicitBoundaryAndCycles) {
    Ref a{{1, 1}, 2}, b{{1, 2}, 1};
    Node n[]{{a, Origin::derived, Version{4, 1}}, {b, Origin::derived, Version{5, 1}}};
    Edge edges[]{{a, b, 0, 0}, {b, a, 0, 0}};
    EXPECT_THROW((void)Lineage(n, edges), std::invalid_argument);
    n[1].origin = Origin::withheld;
    Lineage g(n, {edges, 1});
    auto t = g.trace(a);
    EXPECT_FALSE(t.complete);
    EXPECT_TRUE(t.roots.empty());
    EXPECT_EQ(t.gaps, std::vector<Ref>{b});
    EXPECT_TRUE(g.families().front().unresolved);
}
TEST(Lineage, IterativeLongHistory) {
    std::vector<Node> n;
    std::vector<Edge> e;
    for (Id i = 0; i < 12000; ++i) {
        Ref r{{1, 4}, i};
        n.push_back({r, i ? Origin::derived : Origin::generated, Version{1, 1}});
        if (i)
            e.push_back({r, n[i - 1].ref, 0, 0});
    }
    Lineage g(n, e);
    auto t = g.trace(n.back().ref);
    EXPECT_EQ(t.visited.size(), 12000u);
    EXPECT_EQ(t.roots.front().revision, 0u);
}
} // namespace didpix::data
