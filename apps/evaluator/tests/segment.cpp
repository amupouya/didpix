#include <didpix/apps/evaluator/segment.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Segment, WeightSamplesAndCellsSeparately) {
    data::Ref a{{1, 1}, 2}, b{{1, 2}, 1}, c{{1, 3}, 1};
    Roster roster({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}, {c, 1, 1}});
    mask::Shape grid{5, 1, 3};
    mask::Runs full(grid, {{2, 0, 0, 5}}), one(grid, {{2, 0, 1, 2}}), empty(grid);
    MaskPair rows[]{{a, full, full, &one}, {b, empty, one}, {c, empty, empty}};
    auto result = segment(roster, rows);
    EXPECT_EQ(result.mean_iou.value, .5);
    EXPECT_EQ(result.pooled.metrics.iou.value, .8);
    EXPECT_EQ(result.pooled.dice.value, 8. / 9);
    EXPECT_EQ(result.samples[2].score.dice.reason, eval::Missing::empty_union);
    EXPECT_EQ(result.samples[0].shape.depth, 3u);
}

TEST(Segment, CheckOrderAndSparseScratchCap) {
    data::Ref a{{1, 1}, 2};
    Roster r({}, eval::Split::test, {{a, 1, 1}});
    mask::Runs m({2, 1}, {{0, 0, 0, 1}}), empty({2, 1});
    MaskPair pair{a, m, m, &empty};
    EXPECT_THROW((void)segment(r, {&pair, 1}, 0), std::length_error);
    ++pair.sample.revision;
    EXPECT_THROW((void)segment(r, {&pair, 1}), std::invalid_argument);
}

} // namespace didpix::apps::evaluator
