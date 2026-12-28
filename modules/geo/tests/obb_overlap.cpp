#include <didpix/geo/obb.hpp>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>

namespace {

using namespace didpix::geo;
using std::numbers::pi;

const OBB horizontal{0, 0, 6, 2, 0}, vertical{0, 0, 6, 2, pi / 2}, far{20, 30, 6, 2, 0.1};

TEST(Overlap, PerpendicularAndEquivalentRectangles) {
    const auto score = overlap(horizontal, vertical);
    EXPECT_EQ(score.intersection_area, 4);
    EXPECT_EQ(score.union_area, 20);
    EXPECT_EQ(score.iou, 0.2);
    EXPECT_EQ(overlap(horizontal, OBB{0, 0, 2, 6, pi / 2}).iou, 1);
    EXPECT_EQ(overlap(horizontal, OBB{0, 0, 6, 2, pi}).iou, 1);
    EXPECT_EQ(overlap(far, far).iou, 1);
    EXPECT_EQ(overlap(horizontal, OBB{6, 0, 6, 2, 0}).iou, 0);
    EXPECT_EQ(overlap(horizontal, far).union_area, 24);
}

TEST(Overlap, RotatedSquaresAndFalseEnvelopeMatches) {
    const OBB a{0, 0, 2, 2, 0}, b{0, 0, 2, 2, pi / 4};
    const auto score = overlap(a, b);
    EXPECT_NEAR(score.iou, 1 / std::sqrt(2.), 1e-14);
    EXPECT_NEAR(score.intersection_area, 8 * (std::sqrt(2.) - 1), 1e-14);
    EXPECT_NEAR(overlap(b, a).iou, score.iou, 1e-14);
    const OBB c{2, 2, 2, 2, pi / 4};
    ASSERT_TRUE(intersection(bounds(b), bounds(c)));
    EXPECT_EQ(overlap(b, c).iou, 0);
}

TEST(Overlap, OrderedBatchesAndReferenceReuse) {
    const std::array a{vertical, horizontal, far, horizontal}, b{horizontal, far, far, vertical};
    std::array<BoxOverlap, 6> storage{};
    auto out = std::span(storage).subspan(1, 4);
    overlap(a, b, out);
    EXPECT_EQ(out[0].iou, 0.2);
    EXPECT_EQ(out[1].iou, 0);
    EXPECT_EQ(out[2].iou, 1);
    EXPECT_EQ(out[3].iou, 0.2);
    overlap(horizontal, a, out);
    EXPECT_EQ(out[0].iou, 0.2);
    EXPECT_EQ(out[1].iou, 1);
    EXPECT_EQ(out[2].iou, 0);
    EXPECT_EQ(out[3].iou, 1);
    EXPECT_EQ(storage.front().union_area, 0);
    EXPECT_EQ(storage.back().union_area, 0);
    EXPECT_THROW(overlap(a, b, storage), std::invalid_argument);
    EXPECT_THROW(overlap(horizontal, a, storage), std::invalid_argument);
    EXPECT_THROW((void)overlap(far, OBB{}), std::invalid_argument);
    EXPECT_THROW((void)overlap(far, OBB{1, 1, 1e200, 1e200, 0}), std::range_error);
}

TEST(Overlap, SparseSelectionAndCartesianBlocks) {
    const std::array a{horizontal, vertical, OBB{}}, b{vertical, far, horizontal};
    std::array pairs{BoxPair{1, 0}, BoxPair{0, 1}, BoxPair{0, 0}, BoxPair{1, 0}};
    std::array<BoxOverlap, 4> out{};
    overlap_pairs(a, b, pairs, out);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_EQ(out[1].iou, 0);
    EXPECT_EQ(out[2].iou, 0.2);
    EXPECT_EQ(out[3].iou, 1);
    pairs[1] = {3, 0};
    EXPECT_THROW(overlap_pairs(a, b, pairs, out), std::out_of_range);
    std::array<BoxOverlap, 6> block{};
    overlap_block(std::span(a).first(2), b, block);
    const std::array expected{0.2, 0., 1., 1., 0., 0.2};
    for (std::size_t i = 0; i < block.size(); ++i) {
        EXPECT_EQ(block[i].iou, expected[i]);
    }
    EXPECT_THROW(overlap_block(a, b, out), std::invalid_argument);
    EXPECT_NO_THROW(overlap_block(a, {}, {}));
}

TEST(Overlap, TranslatedRotatedBoxesMatchAnalyticFormula) {
    constexpr std::size_t n = 257;
    const OBB ref{2, -3, 8, 2, std::atan2(4., 3.)};
    std::array<OBB, n> candidates;
    for (std::size_t i = 0; i < n; ++i) {
        const double d = i / 16.;
        candidates[i] = {2 + 0.6 * d, -3 + 0.8 * d, 8, 2, ref.angle};
    }
    std::array<BoxOverlap, n> out{};
    overlap(ref, candidates, out);
    for (std::size_t i = 0; i < n; ++i) {
        const double common = i < 128 ? 16 - i / 8. : 0;
        EXPECT_NEAR(out[i].intersection_area, common, 1e-13);
        EXPECT_NEAR(out[i].union_area, 32 - common, 1e-13);
        EXPECT_NEAR(out[i].iou, common / (32 - common), 1e-14);
    }
}

TEST(Overlap, TranslationCannotEraseDifferentWidths) {
    const OBB a{1e16, 0, 4, 4, 0}, b{1e16, 0, 5, 4, 0};
    for (double angle : {0., 0.7, pi / 2}) {
        auto first = a, second = b;
        first.angle = second.angle = angle;
        const auto score = overlap(first, second);
        EXPECT_NEAR(score.intersection_area, 16, 1e-13);
        EXPECT_NEAR(score.union_area, 20, 1e-13);
        EXPECT_NEAR(score.iou, 0.8, 1e-14);
    }
    const double m = std::numeric_limits<double>::max();
    EXPECT_EQ(overlap(OBB{-m, 0, 2, 2, 0}, OBB{m, 0, 2, 2, 0}).iou, 0);
}

// Independent polygon overlay checks all angles and the second column tile.

TEST(Overlap, TiledScoresMatchGeneralPolygonOverlay) {
    const std::array refs{horizontal, vertical, OBB{1, 1, 7, 3, .6}};
    std::array<OBB, 97> boxes;
    for (int i = 0; i < 97; ++i) {
        boxes[i] = {i % 11 - 5., i % 7 - 3., 1. + i % 5, 1.5 + i % 3, .13 * i};
    }
    std::array<BoxOverlap, 291> result;
    overlap_block(refs, boxes, result);
    for (std::size_t i = 0; i < refs.size(); ++i) {
        for (std::size_t j = 0; j < boxes.size(); ++j) {
            EXPECT_NEAR(result[i * boxes.size() + j].intersection_area,
                        area(intersection(refs[i], boxes[j])), 1e-12);
        }
    }
}

} // namespace
