#include <didpix/mask/edit.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::mask;

TEST(Patch, SeamUndoPreservesOriginalInkAndOtherEdits) {
    const Shape s{1000000, 1000000, 20};
    const TileBudget cap{4, 20};
    auto t = partition(Runs(s, {{2, 31, 31, 32}}), {32, 32, 1}, cap);
    Stamp stamps[]{{{32, 32, 2}, 2}};
    auto ink = brush(s, stamps, Brush::disk, 5);
    auto patch = preview(t, ink, Ink::paint, cap);
    // The disk touches four tiles. Its only cell in the first tile was already set.
    EXPECT_EQ(patch.changes.size(), 3u);
    for (const auto &change : patch.changes) {
        EXPECT_NE(change.index, (Cell{0, 0, 2}));
    }
    EXPECT_EQ(t.size(), 1u);
    EXPECT_THROW(apply(t, patch, {4, 3}), std::length_error);
    EXPECT_EQ(t.size(), 1u);
    apply(t, patch, cap);
    EXPECT_EQ(t.size(), 4u);
    EXPECT_TRUE(t.occupied({32, 32, 2}));
    EXPECT_TRUE(preview(t, ink, Ink::paint, cap).changes.empty());
    EXPECT_THROW(apply(t, patch, cap), std::invalid_argument);
    auto other = preview(t, Runs(s, {{2, 33, 40, 41}}), Ink::paint, cap);
    apply(t, other, cap);
    apply(t, patch, cap, true);
    EXPECT_TRUE(t.occupied({31, 31, 2}));
    EXPECT_TRUE(t.occupied({40, 33, 2}));
    EXPECT_FALSE(t.occupied({32, 32, 2}));
    EXPECT_EQ(t.size(), 2u);
}

TEST(Patch, LateConflictAndCancellationNeverPublishPartialState) {
    const Shape s{8, 1};
    const TileBudget budget{2, 5};
    Tiles grid(s, {4, 1});
    auto p = preview(grid, Runs(s, {{0, 0, 1, 7}}), Ink::paint, budget);
    grid.replace({{{1, 0}, Runs({4, 1}, {{0, 0, 0, 1}})}});
    EXPECT_THROW(apply(grid, p, budget), std::invalid_argument);
    EXPECT_FALSE(grid.occupied({2, 0}));
    auto erase = preview(grid, Runs(s, {{0, 0, 0, 8}}), Ink::erase, budget);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(apply(grid, erase, budget, false, stop.get_token()), std::runtime_error);
    EXPECT_TRUE(grid.occupied({4, 0}));
    apply(grid, erase, budget);
    EXPECT_EQ(grid.size(), 0u);
    apply(grid, erase, budget, true);
    EXPECT_TRUE(grid.occupied({4, 0}));
}

} // namespace
