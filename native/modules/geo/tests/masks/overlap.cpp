#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <bit>
#include <random>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

const MaskSize grid{4, 2};
const Pixels a_pixels{1, 1, 1, 0, 0, 1, 0, 0};
const Counts b_runs{1, 2, 2, 3};
const Counts zero_runs{8};
const Mask a{grid, a_pixels};
const RLE b{grid, b_runs}, blank{grid, zero_runs};

TEST(Overlap, IoUAndDiceHaveSeparateDenominators) {
    const auto result = overlap(a, b);
    EXPECT_EQ(result.intersection_area, 3u);
    EXPECT_EQ(result.union_area, 6u);
    EXPECT_EQ(result.iou, 0.5);
    EXPECT_EQ(result.dice, 2. / 3);
    EXPECT_EQ(overlap(b, a), result);
    EXPECT_EQ(overlap(a, a).iou, 1);
    EXPECT_EQ(overlap(b, b).dice, 1);
    EXPECT_EQ(overlap(a, blank).iou, 0);
    EXPECT_EQ(overlap(blank, b).dice, 0);
    EXPECT_EQ(overlap(blank, blank), (MaskOverlap{0, 0, {}, {}}));
    EXPECT_EQ(overlap(Mask{{0, 2}, {}}, RLE{{0, 2}, {}}), (MaskOverlap{0, 0, {}, {}}));
}

TEST(Overlap, MaximumGridDoesNotOverflowDice) {
    constexpr MaskSize size{UINT32_MAX, UINT32_MAX};
    constexpr auto n = std::uint64_t{UINT32_MAX} * UINT32_MAX;
    const Counts full{0, n}, part{0, n / 2, n - n / 2};
    const RLE all{size, full};
    EXPECT_EQ(overlap(all, all), (MaskOverlap{n, n, 1, 1}));
    const auto score = overlap(all, RLE{size, part});
    EXPECT_EQ(score.intersection_area, n / 2);
    EXPECT_EQ(score.union_area, n);
    EXPECT_EQ(score.iou, 0.5);
    EXPECT_EQ(score.dice, 2. / 3);
}

TEST(Overlap, AlignedAndReferenceBatchesKeepOrderAndGuards) {
    const std::array<MaskView, 4> first{a, b, blank, blank}, second{b, b, blank, a};
    std::array<MaskOverlap, 6> storage{};
    auto out = std::span(storage).subspan(1, 4);
    overlap(first, second, out);
    EXPECT_EQ(out[0].iou, 0.5);
    EXPECT_EQ(out[1].iou, 1);
    EXPECT_FALSE(out[2].iou);
    EXPECT_EQ(out[3].iou, 0);
    overlap(a, first, out);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_EQ(out[1].iou, 0.5);
    EXPECT_EQ(out[2].iou, 0);
    EXPECT_EQ(out[3].iou, 0);
    EXPECT_FALSE(storage.front().iou);
    EXPECT_FALSE(storage.back().iou);
    EXPECT_THROW(overlap(first, second, storage), std::invalid_argument);
    EXPECT_THROW(overlap(a, second, storage), std::invalid_argument);
}

TEST(Overlap, SparseIndicesAndRowMajorBlocks) {
    const std::array<MaskView, 3> left{a, b, Mask{grid, {}}}, right{b, blank, a};
    std::array pairs{BoxPair{0, 2}, BoxPair{0, 0}, BoxPair{1, 1}, BoxPair{0, 2}};
    std::array<MaskOverlap, 4> out{};
    overlap_pairs(left, right, pairs, out);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_EQ(out[1].iou, 0.5);
    EXPECT_EQ(out[2].iou, 0);
    EXPECT_EQ(out[3], out[0]);
    pairs[0] = {3, 0};
    EXPECT_THROW(overlap_pairs(left, right, pairs, out), std::out_of_range);
    std::array<MaskOverlap, 6> block{};
    overlap_block(std::span(left).first(2), right, block);
    const std::array expected{0.5, 0., 1., 1., 0., 0.5};
    for (std::size_t i = 0; i < block.size(); ++i)
        EXPECT_EQ(block[i].iou, expected[i]);
    EXPECT_THROW(overlap_block(left, right, block), std::invalid_argument);
    EXPECT_NO_THROW(overlap_block(left, {}, {}));
}

TEST(Overlap, IncompatibleGridsAndInvalidValuesAreRejected) {
    const Mask wrong{{2, 4}, a_pixels};
    EXPECT_THROW((void)overlap(a, wrong), std::invalid_argument);
    EXPECT_THROW((void)overlap(a, RLE{grid, Counts{1, 2}}), std::invalid_argument);
    EXPECT_THROW((void)overlap(Mask{grid, Pixels(8, 2)}, b), std::invalid_argument);
    const std::array<MaskView, 2> mixed{wrong, a}, valid{b, blank};
    std::array<MaskOverlap, 4> output{};
    EXPECT_THROW(overlap_block(mixed, valid, output), std::invalid_argument);
    EXPECT_THROW(overlap(a, mixed, std::span(output).first(2)), std::invalid_argument);
    overlap(mixed, mixed, std::span(output).first(2));
    EXPECT_EQ(output[0].iou, 1);
    EXPECT_EQ(output[1].iou, 1);
}

TEST(Overlap, CompareAllEncodingsAgainstIndependentBitCounts) {
    std::mt19937 gen(49);
    for (unsigned iteration = 0; iteration < 1024; ++iteration) {
        const std::uint32_t x = gen(), y = gen();
        Pixels l(32), r(32);
        for (unsigned i = 0; i < 32; ++i) {
            l[i] = (x >> i) & 1u;
            r[i] = (y >> i) & 1u;
        }
        const Mask left{{8, 4}, l}, right{{8, 4}, r};
        const auto lc = encode(left), rc = encode(right);
        const auto shared = std::popcount(x & y), total = std::popcount(x | y);
        for (auto first : std::array<MaskView, 2>{left, RLE{left.size, lc}})
            for (auto second : std::array<MaskView, 2>{right, RLE{right.size, rc}}) {
                const auto score = overlap(first, second);
                EXPECT_EQ(score.intersection_area, static_cast<unsigned>(shared));
                EXPECT_EQ(score.union_area, static_cast<unsigned>(total));
                ASSERT_TRUE(total);
                EXPECT_EQ(score.iou, double(shared) / total);
                EXPECT_EQ(score.dice, 2. * shared / (std::popcount(x) + std::popcount(y)));
            }
    }
}
} // namespace
