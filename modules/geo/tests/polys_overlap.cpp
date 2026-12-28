#include <didpix/geo/polys.hpp>
#include <gtest/gtest.h>

#include <array>
#include <stdexcept>

namespace {

using namespace didpix::geo;

const Polys square{{{{0, 0}, {2, 0}, {2, 2}, {0, 2}}, {}}};
const Polys offset{{{{1, 1}, {3, 1}, {3, 3}, {1, 3}}, {}}};
const Polys adjacent{{{{2, 0}, {4, 0}, {4, 2}, {2, 2}}, {}}};

TEST(Overlap, EqualSubpixelRegionsHaveUnitScoreWithoutSnappingNearMatches) {
    const Polys tri{{{{0.1, 0.2}, {1.4, 1.1}, {0.7, 1}}, {}}};
    Polys other{{{{0.7, 1}, {1.4, 1.1}, {0.1, 0.2}}, {}}};
    const auto same = overlap(tri, tri);
    EXPECT_EQ(same.intersection_area, same.union_area);
    EXPECT_EQ(same.iou, 1);
    EXPECT_EQ(overlap(tri, other).iou, 1);
    other[0].shell.front().y += 1e-10;
    const auto near = overlap(tri, other);
    ASSERT_TRUE(near.iou);
    EXPECT_LT(*near.iou, 1.);
}

TEST(Overlap, AreasAndScoresAreSymmetric) {
    const auto score = overlap(square, offset);
    EXPECT_EQ(score.intersection_area, 1);
    EXPECT_EQ(score.union_area, 7);
    EXPECT_EQ(score.iou, 1. / 7);
    EXPECT_EQ(overlap(offset, square).iou, 1. / 7);
    EXPECT_EQ(overlap(square, square).iou, 1);
    EXPECT_EQ(overlap(square, adjacent).iou, 0);
}

TEST(Overlap, HolesAndDisconnectedComponents) {
    const Polys frame{{{{-1, -1}, {4, -1}, {4, 4}, {-1, 4}}, {square[0].shell}}};
    EXPECT_EQ(overlap(frame, square).iou, 0);
    const auto score = overlap(frame, offset);
    EXPECT_EQ(score.intersection_area, 3);
    EXPECT_EQ(score.union_area, 22);
    EXPECT_EQ(score.iou, 3. / 22);
    const Polys two{square[0], {{{5, 0}, {6, 0}, {6, 1}, {5, 1}}, {}}};
    EXPECT_EQ(overlap(two, square).iou, 0.8);
}

TEST(Overlap, ZeroUnionIsUndefinedAndBadGeometryStillFails) {
    const auto empty = overlap(Polys{}, Polys{});
    EXPECT_EQ(empty.union_area, 0);
    EXPECT_EQ(empty.intersection_area, 0);
    EXPECT_FALSE(empty.iou);
    EXPECT_EQ(overlap(square, Polys{}).iou, 0);
    EXPECT_THROW((void)overlap(Polys{}, Polys(1)), std::invalid_argument);
    const Polys huge{{{{0, 0}, {1e200, 0}, {1e200, 1e200}, {0, 1e200}}, {}}};
    EXPECT_THROW((void)overlap(huge, square), std::range_error);
}

TEST(Overlap, AlignedAndReferenceBatchesKeepOrderAndGuards) {
    const std::array a{square, offset, Polys{}, adjacent}, b{offset, offset, Polys{}, square};
    std::array<PolyOverlap, 6> out{};
    auto scores = std::span(out).subspan(1, 4);
    overlap(a, b, scores);
    EXPECT_EQ(scores[0].iou, 1. / 7);
    EXPECT_EQ(scores[1].iou, 1);
    EXPECT_FALSE(scores[2].iou);
    EXPECT_EQ(scores[3].iou, 0);
    overlap(square, b, scores);
    EXPECT_EQ(scores[0].iou, 1. / 7);
    EXPECT_EQ(scores[1].iou, 1. / 7);
    EXPECT_EQ(scores[2].iou, 0);
    EXPECT_EQ(scores[3].iou, 1);
    EXPECT_FALSE(out.front().iou);
    EXPECT_FALSE(out.back().iou);
    EXPECT_THROW(overlap(a, b, out), std::invalid_argument);
    EXPECT_THROW(overlap(a, std::span(b).first(3), scores), std::invalid_argument);
    EXPECT_THROW(overlap(square, b, out), std::invalid_argument);
    EXPECT_NO_THROW(overlap(square, {}, {}));
}

TEST(Overlap, ManyCandidatesMatchIndependentRectangleFormula) {
    std::vector<Polys> cases;
    for (int i = 0; i < 257; ++i) {
        const double x = i / 64.;
        cases.push_back({{{{x, 0}, {x + 2, 0}, {x + 2, 2}, {x, 2}}, {}}});
    }
    std::vector<PolyOverlap> scores(cases.size());
    overlap(square, cases, scores);
    for (std::size_t i = 0; i < cases.size(); ++i) {
        const double common = i < 128 ? 4 - i / 32. : 0.;
        EXPECT_EQ(scores[i].intersection_area, common);
        EXPECT_EQ(scores[i].union_area, 8 - common);
        EXPECT_EQ(scores[i].iou, common / (8 - common));
    }
}

} // namespace
