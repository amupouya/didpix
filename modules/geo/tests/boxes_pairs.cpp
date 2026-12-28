#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace didpix::geo;
constexpr std::array<XYXY, 2> rows{{{0, 0, 2, 2}, {2, 0, 4, 2}}};
constexpr std::array<XYXY, 3> cols{{{0, 0, 2, 2}, {1, 1, 3, 3}, {2, 0, 3, 1}}};
// Independently computed intersection and union areas in row-major order.
constexpr std::array<BoxOverlap, 6> expected{
    {{4, 4, 1}, {1, 7, 1. / 7}, {0, 5, 0}, {0, 8, 0}, {1, 7, 1. / 7}, {1, 4, 0.25}}};

void check_score(BoxOverlap value, BoxOverlap want) {
    EXPECT_DOUBLE_EQ(value.intersection_area, want.intersection_area);
    EXPECT_DOUBLE_EQ(value.union_area, want.union_area);
    EXPECT_DOUBLE_EQ(value.iou, want.iou);
}

TEST(Pairs, ReorderedAndRepeatedIndices) {
    const std::array<BoxPair, 4> selected{{{1, 2}, {0, 0}, {0, 1}, {1, 2}}};
    std::array<BoxOverlap, 4> out{};
    overlap_pairs(rows, cols, selected, out);
    check_score(out[0], expected[5]);
    check_score(out[1], expected[0]);
    check_score(out[2], expected[1]);
    check_score(out[3], expected[5]);
}

TEST(Pairs, ExplicitRectangularBlocksAndSlices) {
    std::array<BoxOverlap, 6> out{};
    overlap_block(rows, cols, out);
    for (std::size_t i = 0; i < out.size(); ++i) {
        check_score(out[i], expected[i]);
    }
    std::array<BoxOverlap, 2> tile{};
    for (std::size_t j = 0; j < cols.size(); ++j) {
        overlap_block(rows, std::span(cols).subspan(j, 1), tile);
        check_score(tile[0], expected[j]);
        check_score(tile[1], expected[j + 3]);
    }
}

TEST(Pairs, EmptyAndIncorrectOutputSizes) {
    EXPECT_NO_THROW(overlap_pairs(rows, cols, {}, {}));
    EXPECT_NO_THROW(overlap_block({}, cols, {}));
    EXPECT_NO_THROW(overlap_block(rows, {}, {}));
    std::array<BoxOverlap, 1> out{{{42, 43, 44}}};
    EXPECT_THROW(overlap_block(rows, cols, out), std::invalid_argument);
    EXPECT_THROW(overlap_pairs(rows, cols, {}, out), std::invalid_argument);
    EXPECT_EQ(out[0].iou, 44);
}

TEST(Pairs, RejectsInvalidIndicesBeforeAccess) {
    std::array<BoxOverlap, 1> out{};
    for (auto pair :
         {BoxPair{2, 0}, BoxPair{0, 3}, BoxPair{0, std::numeric_limits<std::size_t>::max()}}) {
        EXPECT_THROW(overlap_pairs(rows, cols, std::array{pair}, out), std::out_of_range);
    }
}

TEST(Pairs, SparseSelectionOnlyVisitsReferencedBoxes) {
    // All unselected rows are deliberately invalid, so a full scan would throw.
    std::vector<XYXY> boxes(100000);
    boxes.front() = rows[0];
    boxes.back() = cols[1];
    std::array<BoxOverlap, 1> out{};
    overlap_pairs(boxes, boxes, std::array{BoxPair{0, boxes.size() - 1}}, out);
    check_score(out[0], expected[1]);
    EXPECT_THROW(overlap_pairs(boxes, boxes, (std::array{BoxPair{0, 1}}), out),
                 std::invalid_argument);
}

} // namespace
