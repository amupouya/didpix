#include <didpix/data/group.hpp>
#include <algorithm>
#include <gtest/gtest.h>
#include <array>

namespace didpix::data {

TEST(Group, CandidateIsNotEquivalenceAndWitnessUsesRealEdges) {
    Ref a{{1, 1}, 0}, b{{1, 2}, 0}, c{{1, 3}, 0}, d{{1, 4}, 0};
    Ref keys[]{d, b, a, c};
    Group g{Relation::video, 0, 1}, h{Relation::duplicate, 0, 1};
    Membership facts[]{{g, a, 1}, {g, b, 2}, {h, b, 3}, {h, c, 4}, {h, d, 5, false, 0.9},
                       {g, a, 1}};
    Groups groups(keys, facts);
    EXPECT_EQ(groups.members(g).size(), 2u);
    EXPECT_EQ(groups.groups(b).size(), 2u);
    EXPECT_EQ(groups.overlap(g, h), std::vector<Ref>{b});
    auto comp = groups.components(std::array{Relation::video, Relation::duplicate});
    EXPECT_EQ(comp.leader(c), a);
    EXPECT_EQ(comp.leader(d), d);
    auto path = comp.path(c, a);
    ASSERT_TRUE(path);
    ASSERT_EQ(path->size(), 2u);
    EXPECT_EQ(path->front().to, b);
    EXPECT_EQ(path->back().to_evidence, 1u);
    EXPECT_FALSE(comp.path(a, d));
    EXPECT_EQ(comp.expand(std::array{b}), (std::vector<Ref>{a, b, c}));
    facts[2].confirmed = false;
    EXPECT_EQ(
        Groups(keys, facts).components(std::array{Relation::video, Relation::duplicate}).leader(c),
        c);
}

TEST(Group, RejectsStaleAndContradictoryEvidence) {
    Ref keys[]{{{1, 1}, 0}};
    Membership facts[]{{{}, keys[0], 1}, {{}, keys[0], 1, false}};
    EXPECT_THROW((void)Groups(keys, facts), std::invalid_argument);
    facts[1].member.revision = 1;
    EXPECT_THROW((void)Groups(keys, facts), std::invalid_argument);
}

TEST(Group, SkewedMembershipAvoidsPairs) {
    std::vector<Ref> keys;
    std::vector<Membership> facts;
    for (Id i = 0; i < 10000; ++i) {
        keys.push_back({{2, i}, 1});
        facts.push_back({{}, keys.back(), i});
    }
    auto groups = Groups(keys, facts).components(std::array{Relation::video}, {.bytes = 8000000});
    EXPECT_EQ(groups.leader(keys.back()), keys.front());
    EXPECT_THROW((void)groups.path(keys.front(), keys.back(), {.output = 0}), std::length_error);
}

} // namespace didpix::data

namespace didpix::data {

TEST(Group, PermutedComponentsMatchIndependentFloodFill) {
    std::vector<Ref> keys;
    for (Id i = 0; i < 64; ++i) {
        keys.push_back({{4, i}, 0});
    }
    std::vector<Membership> facts;
    bool adjacency[64][64]{};
    for (Id i = 0; i < 54; ++i) {
        Id j = (i * 17 + 2) % 60;
        Group g{Relation::session, 1, i};
        facts.push_back({g, keys[i], i});
        facts.push_back({g, keys[j], i + 100});
        adjacency[i][j] = adjacency[j][i] = true;
    }
    for (int pass = 0; pass < 2; ++pass) {
        Components graph(keys, facts, std::array{Relation::session});
        for (std::size_t i = 0; i < 64; ++i) {
            std::vector<std::size_t> queue{i};
            bool seen[64]{};
            seen[i] = true;
            for (std::size_t j = 0; j < queue.size(); ++j) {
                for (std::size_t k = 0; k < 64; ++k) {
                    if (adjacency[queue[j]][k] && !seen[k]) {
                        seen[k] = true;
                        queue.push_back(k);
                    }
                }
            }
            EXPECT_EQ(graph.leader(keys[i]), keys[*std::min_element(queue.begin(), queue.end())]);
        }
        std::reverse(facts.begin(), facts.end());
    }
}

} // namespace didpix::data
