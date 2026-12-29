#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <bit>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace didpix::geo;
constexpr XYXY a{0, 0, 2, 2}, b{1, 1, 3, 3}, c{2, 0, 4, 2};

TEST(Overlap, IntersectionUnionAndIoU) {
    const auto score = overlap(a, b);
    EXPECT_EQ(score.intersection_area, 1);
    EXPECT_EQ(score.union_area, 7);
    EXPECT_DOUBLE_EQ(score.iou, 1. / 7);
    EXPECT_EQ(overlap(b, a).iou, score.iou);
    EXPECT_EQ(overlap(a, {0.5, 0.5, 1.5, 1.5}).iou, 0.25);
    EXPECT_EQ(overlap(a, c).iou, 0);
    EXPECT_EQ(overlap(a, {10, 10, 20, 20}).union_area, 104);
}

TEST(Overlap, MatchesCellCountsForEveryRectangleOnThreeByThreeGrid) {
    // One bit per unit cell gives an independent area oracle for all 36 x 36 pairs.
    struct Sample {
        XYXY box;
        unsigned cells;
    };

    std::vector<Sample> samples;
    for (int top = 0; top < 3; ++top) {
        for (int left = 0; left < 3; ++left) {
            for (int bottom = top + 1; bottom <= 3; ++bottom) {
                for (int right = left + 1; right <= 3; ++right) {
                    unsigned cells = 0;
                    for (int y = top; y < bottom; ++y) {
                        for (int x = left; x < right; ++x) {
                            cells |= 1u << (3 * y + x);
                        }
                    }
                    samples.push_back(
                        {{double(left), double(top), double(right), double(bottom)}, cells});
                }
            }
        }
    }

    ASSERT_EQ(samples.size(), 36u);
    for (const auto &first : samples) {
        for (const auto &second : samples) {
            const double shared = std::popcount(first.cells & second.cells);
            const double total = std::popcount(first.cells | second.cells);
            const auto result = overlap(first.box, second.box);
            EXPECT_EQ(result.intersection_area, shared);
            EXPECT_EQ(result.union_area, total);
            EXPECT_DOUBLE_EQ(result.iou, shared / total);
        }
    }
}

TEST(Overlap, AlignedAndOneToManyHaveIndependentLayouts) {
    const std::array x{a, b, c}, y{b, b, a};
    std::array<BoxOverlap, 3> out{};
    overlap(x, y, out);
    EXPECT_DOUBLE_EQ(out[0].iou, 1. / 7);
    EXPECT_EQ(out[1].iou, 1);
    EXPECT_EQ(out[2].iou, 0);
    overlap(a, x, out);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_DOUBLE_EQ(out[1].iou, 1. / 7);
    EXPECT_EQ(out[2].iou, 0);
    EXPECT_THROW(overlap(x, std::span(y).first(2), out), std::invalid_argument);
    EXPECT_THROW(overlap(XYXY{}, x, out), std::invalid_argument);
}

TEST(Overlap, DistinguishesIntermediateAndActualOverflow) {
    constexpr double top = std::numeric_limits<double>::max();
    const XYXY huge{0, 0, top, 1};
    EXPECT_EQ(overlap(huge, huge).iou, 1);
    const XYXY wide{-top, 0, top, 0.25};
    const XYXY tall{0, -top, 0.25, top};
    EXPECT_EQ(overlap(wide, wide).intersection_area, top / 2);
    EXPECT_EQ(overlap(tall, tall).union_area, top / 2);
    EXPECT_THROW((void)overlap(huge, {-top, 0, 0, 1}), std::range_error);
    EXPECT_THROW((void)overlap(a, XYXY{}), std::invalid_argument);
}

} // namespace
