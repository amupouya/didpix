#include <didpix/apps/explorer/inventory.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::explorer {
namespace {
constexpr std::string_view suffixes[]{".jpg", ".png"};
constexpr fmt::PairRule rule{"images", "labels", suffixes, ".txt"};

fmt::Profile profile(std::string task) {
    fmt::Profile p{{"example", "1", "rows", "image", std::move(task)}, "normalized", "edges"};
    p.operations[1] = {fmt::Status::partial, "no holes", "fixture"};
    return p;
}
} // namespace

TEST(Inventory, CompetingFolderConventionsStayVisible) {
    fmt::Layout files({{{1, 1}, "images/a.png", 2},
                       {{2, 1}, "images/b.jpg", 3},
                       {{3, 1}, "labels/a.txt", 12},
                       {{4, 1}, "images/a.txt", 4}});
    fmt::PairRule options[]{
        rule, {"images", "images", suffixes, ".txt"}, {"images", "annotations", suffixes, ".xml"}};
    auto choices = layouts(files, options);
    ASSERT_EQ(choices.size(), 2u);
    EXPECT_EQ(choices[0].rule, 0u);
    EXPECT_EQ(choices[1].rule, 1u);
    EXPECT_EQ(choices[0].paired, 1u);
    EXPECT_EQ(choices[1].missing, 1u);
    EXPECT_THROW((void)layouts(files, options, {.matches = 1}), std::length_error);
}

TEST(Inventory, MixedPatchReportsRemovalAndAddition) {
    data::Sample before{{{1, 2}, 1}}, added{{{1, 9}, 1}};
    data::Snapshot base({{1, 2}}, {&before, 1});
    data::Patch edits[]{{before.ref.key, {}}, {added.ref.key, added}};
    auto next = refresh(base, {{1, 3}, {{1, 2}}}, edits);
    EXPECT_EQ(next.changes.at(0).kind, data::Kind::removed);
    EXPECT_EQ(next.changes.at(1).kind, data::Kind::added);
    EXPECT_EQ(next.snapshot.at(0).ref, added.ref);
}

TEST(Inventory, ResolveOnlyWithCompleteStructuralEvidence) {
    fmt::Layout files(
        {{{4, 1}, "images/a.jpg", 20}, {{8, 1}, "labels/a.txt", 32}, {{9, 1}, "images/b.png", 12}});
    auto a = profile("polygon"), b = profile("obb");
    fmt::Profiles profiles({a, b});
    fmt::Evidence facts[]{{a.key, fmt::Signal::structure, 8, 2, "quad"},
                          {b.key, fmt::Signal::structure, 8, 2, "corners"}};
    auto result = discover(files, profiles, facts, true, rule);
    EXPECT_EQ(result.format.state, fmt::Resolution::ambiguous);
    ASSERT_EQ(result.pairs.size(), 2u);
    EXPECT_EQ(result.pairs[1].kind, fmt::Association::Kind::missing);
    EXPECT_FALSE(result.ready());
    EXPECT_FALSE(discover(files, profiles, facts, false, rule, b.key).ready());
    EXPECT_TRUE(discover(files, profiles, facts, true, rule, b.key).ready());
    facts[1].signal = fmt::Signal::contradicts;
    EXPECT_FALSE(discover(files, profiles, facts, true, rule, b.key).ready());
    facts[1].resource = 10;
    EXPECT_THROW((void)discover(files, profiles, facts, true), std::invalid_argument);
}

TEST(Inventory, SameStemNeverPicksTheFirstImage) {
    fmt::Layout files(
        {{{1, 1}, "images/a.png", 2}, {{2, 1}, "images/a.jpg", 3}, {{3, 1}, "labels/a.txt", 12}});
    auto p = profile("box");
    fmt::Evidence fact{p.key, fmt::Signal::structure, 3, 0, "rows"};
    auto result = discover(files, fmt::Profiles({p}), {&fact, 1}, true, rule);
    EXPECT_TRUE(result.ambiguous_paths);
    EXPECT_FALSE(result.ready());
    EXPECT_EQ(result.pairs.size(), 3u);
}

TEST(Inventory, RefreshSharesOtherBlocksAndPreservesOriginal) {
    data::Sample rows[]{{.ref = {{1, 1}, 1}, .locator = "a"}, {{{1, 2}, 1}}, {{{1, 3}, 1}}};
    data::Snapshot base({{1, 1}}, rows, 1);
    auto renamed = rows[0];
    renamed.locator = "renamed";
    ++renamed.ref.revision;
    data::Patch patch{renamed.ref.key, renamed};
    auto result = refresh(base, {{1, 2}, {{1, 1}}}, {&patch, 1});
    EXPECT_EQ(result.snapshot.at(0).locator, "renamed");
    EXPECT_EQ(base.at(0).locator, "a");
    EXPECT_TRUE(result.changes.front().differs(data::Aspect::locator));
    EXPECT_EQ(result.cost.shared, 2u);
    patch.replacement = rows[0];
    EXPECT_THROW((void)refresh(base, {{1, 2}, {{1, 1}}}, {&patch, 1}), std::invalid_argument);
}

TEST(Inventory, CompetingExtensionsAndOrphanCountEveryResource) {
    fmt::Layout inventory({{{1, 1}, "images/car.png", 3},
                           {{2, 1}, "images/car.jpg", 4},
                           {{3, 1}, "labels/car.txt", 8},
                           {{4, 1}, "labels/other.txt", 2}});
    auto candidates = layouts(inventory, {&rule, 1});
    ASSERT_EQ(candidates.size(), 1u);
    EXPECT_EQ(candidates[0].ambiguous, 3u);
    EXPECT_EQ(candidates[0].orphans, 1u);
    EXPECT_EQ(candidates[0].paired, 0u);
}
} // namespace didpix::apps::explorer
