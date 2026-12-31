#include <didpix/mask/overlap.hpp>
#include <gtest/gtest.h>
#include <array>
#include <random>

namespace {

using namespace didpix::mask;
const Shape s{9, 3};
const Runs a(s, {{0, 0, 0, 4}, {0, 1, 1, 6}}), b(s, {{0, 0, 2, 6}, {0, 1, 0, 3}, {0, 2, 1, 3}}),
    empty(s);

TEST(Overlap, UndefinedOnlyForTwoEmptySets) {
    const Overlap want{9, 9, 4, 14, 4. / 14, 8. / 18};
    EXPECT_EQ(overlap(a, b), want);
    EXPECT_EQ(overlap(b, a), want);
    EXPECT_EQ(overlap(a, a).iou, 1);
    EXPECT_EQ(overlap(a, empty).dice, 0);
    EXPECT_FALSE(overlap(empty, empty).iou);
    EXPECT_FALSE(overlap(empty, empty).dice);
    EXPECT_THROW((void)overlap(a, Runs({3, 9})), std::invalid_argument);
    const Shape large{UINT32_MAX, 3};
    const Runs r(large, {{0, 0, 0, UINT32_MAX}, {0, 1, 0, UINT32_MAX}});
    EXPECT_EQ(overlap(r, r).intersection, 2ULL * UINT32_MAX);
}

TEST(Overlap, IndependentVoxelCountsAcrossDifferentTileLayouts) {
    std::mt19937 gen(37);
    const Shape shape{33, 19, 5};
    std::vector<std::uint8_t> x(cells(shape)), y(x.size());
    std::uint64_t nx = 0, ny = 0, both = 0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        x[i] = gen() % 3 == 0;
        y[i] = gen() % 4 == 0;
        nx += x[i];
        ny += y[i];
        both += x[i] && y[i];
    }
    const auto left = dense(x, shape), right = dense(y, shape);
    const Overlap oracle{
        nx, ny, both, nx + ny - both, double(both) / (nx + ny - both), 2. * both / (nx + ny)};
    EXPECT_EQ(overlap(left, right), oracle);
    const TileBudget cap{1000, 4000};
    const auto l = partition(encode(left, x.size()), {7, 4, 3}, cap);
    const auto r = partition(encode(right, y.size()), {5, 6, 2}, cap);
    EXPECT_EQ(overlap(l, r, {32, 84}), oracle);
    EXPECT_THROW((void)overlap(l, r, {0, 0}), std::length_error);
    auto aligned = partition(encode(right, y.size()), l.block(), cap);
    EXPECT_EQ(overlap(l, aligned, {0, 0}), oracle);
}

TEST(Overlap, SparseTilesMissingFromEitherSide) {
    const TileBudget cap{9, 10};
    auto left = partition(a, {2, 1}, cap), right = partition(b, {2, 1}, cap);
    EXPECT_EQ(overlap(left, right, {0, 0}), overlap(a, b));
    EXPECT_EQ(overlap(Tiles(s, {3, 3}), right, {0, 0}).right, 9u);
    EXPECT_THROW((void)overlap(Tiles({1, 1}, {1, 1}), right, cap), std::invalid_argument);
}

TEST(Overlap, SelectedPairsDuplicatesAndBoundedBlocks) {
    const Runs left[]{a, empty}, right[]{empty, b, a};
    std::array<Overlap, 8> storage{};
    auto out = std::span(storage).subspan(1, 6);
    overlap_block(left, right, out);
    EXPECT_EQ(out[0].iou, 0);
    EXPECT_EQ(out[1].intersection, 4u);
    EXPECT_EQ(out[2].iou, 1);
    EXPECT_FALSE(out[3].iou);
    EXPECT_EQ(out[4].iou, 0);
    EXPECT_EQ(out[5].iou, 0);
    EXPECT_FALSE(storage.front().iou);
    EXPECT_FALSE(storage.back().iou);
    const Pair pairs[]{{0, 2}, {1, 0}, {0, 2}};
    overlap_pairs(left, right, pairs, out.first(3));
    EXPECT_EQ(out[0], out[2]);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_FALSE(out[1].iou);
    overlap(a, right, out.first(3));
    EXPECT_EQ(out[1].intersection, 4u);
    overlap(left, left, out.first(2));
    EXPECT_EQ(out[0].dice, 1);
    EXPECT_FALSE(out[1].dice);
    const Pair bad[]{{2, 0}};
    EXPECT_THROW(overlap_pairs(left, right, bad, out.first(1)), std::out_of_range);
    EXPECT_THROW(overlap_block(left, right, out.first(5)), std::invalid_argument);
    EXPECT_NO_THROW(overlap_block(left, {}, {}));
}

TEST(Overlap, SelfBlockMirrorsDirectionalCountsAndHandlesPartialAliases) {
    const Runs masks[]{empty, a, Runs(s, {{0, 0, 2, 5}})};
    std::array<Overlap, 9> out{};
    overlap_block(masks, masks, out);
    EXPECT_FALSE(out[0].iou);
    EXPECT_EQ(out[4].intersection, 9u);
    EXPECT_EQ(out[5], (Overlap{9, 3, 2, 10, .2, 1. / 3}));
    EXPECT_EQ(out[7], (Overlap{3, 9, 2, 10, .2, 1. / 3}));
    EXPECT_EQ(out[8].dice, 1);
    overlap_block(masks, std::span(masks).first(2), std::span(out).first(6));
    EXPECT_EQ(out[5], (Overlap{3, 9, 2, 10, .2, 1. / 3}));
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(overlap_block(masks, masks, out, stop.get_token()), std::runtime_error);
}

} // namespace
