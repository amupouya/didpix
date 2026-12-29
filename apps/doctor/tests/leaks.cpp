#include <didpix/apps/doctor/leaks.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::doctor {
TEST(Leaks, ByteEqualitySeparatesHashCollisionsAndCandidates) {
    std::byte a[]{std::byte{1}}, b[]{std::byte{2}};
    Copy rows[]{{{{1, 1}, 1}, 0, {1, 2, 3}, a},
                {{{1, 2}, 1}, 1, {1, 2, 3}, b},
                {{{1, 3}, 1}, 1, {1, 2, 3}, a},
                {{{1, 4}, 1}, 1, {1, 2, 5}, {}},
                {{{1, 5}, 1}, 0, {1, 2, 5}, {}}};
    Report r({1, 1});
    copies(r, rows);
    ASSERT_EQ(r.total(), 4u);
    EXPECT_EQ(r.count(Severity::error), 2u);
    EXPECT_EQ(r.count(Severity::warning), 2u);
    EXPECT_EQ(r.findings()[0].where.peer, rows[2].sample);
    EXPECT_EQ(r.findings()[1].where.peer, rows[0].sample);
    rows[2].signature.profile++;
    EXPECT_THROW(copies(r, rows), std::invalid_argument);
}

TEST(Leaks, MissingEvidenceCannotAccuseTwoDifferentKnownPayloads) {
    std::byte a[]{std::byte{1}}, b[]{std::byte{2}};
    Copy rows[]{{{{1, 1}, 1}, 0, {1, 2, 3}, {}},
                {{{1, 2}, 1}, 0, {1, 2, 3}, a},
                {{{1, 3}, 1}, 1, {1, 2, 3}, b}};
    Report r({1, 1});
    copies(r, rows);
    ASSERT_EQ(r.total(), 2u);
    for (const auto &item : r.findings()) {
        EXPECT_NE(item.where.sample, rows[1].sample);
        EXPECT_NE(item.where.peer, rows[1].sample);
    }
}

TEST(Leaks, CropWitnessAndFrozenHoldoutRemainUnchanged) {
    data::Ref parent{{1, 4}, 1}, crop{{1, 11}, 2};
    data::Partition parts[]{{0}, {1, true}};
    data::Node nodes[]{{parent, data::Origin::original},
                       {crop, data::Origin::derived, data::Version{2, 1}}};
    data::Edge edge{crop, parent, 0, 0};
    data::Lineage graph(nodes, {&edge, 1});
    data::Relation hard[]{data::Relation::ancestry};
    data::Assignment rows[]{{parent, 1, 1, true}, {crop, 0, 0}};
    data::Split split(rows, {}, &graph, {parts, hard});
    Report r({1, 1});
    leaks(r, split);
    auto findings = r.findings();
    auto it = std::ranges::find(findings, Rule::split_leak, &Finding::rule);
    ASSERT_NE(it, findings.end());
    auto path = split.components().path(*it->where.sample, *it->where.peer);
    ASSERT_TRUE(path);
    EXPECT_EQ(path->size(), 1u);
    EXPECT_EQ(rows[0].assigned, 1u);
    EXPECT_TRUE(rows[0].fixed);
}

TEST(Leaks, TruncatedProviderCannotCertifySuccess) {
    data::Partition parts[]{{0}};
    data::Assignment row{{{1, 1}, 1}, {}, {}};
    data::Split split({&row, 1}, {}, nullptr, {parts}, {.output = 0});
    Report r({1, 1});
    leaks(r, split);
    EXPECT_FALSE(r.complete());
    EXPECT_FALSE(r.clean());
}
} // namespace didpix::apps::doctor
