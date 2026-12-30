#include <didpix/predict/nms.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Nms, SeamMergesPartialDuplicateAndPreservesNeighbor) {
    std::array r{Region{{1, 2}, 1, 1, {8, .9, 1}, {0, 0, 10, 10}},
                 Region{{1, 2}, 2, 0, {8, .8, 1}, {6, 0, 10, 10}},
                 Region{{1, 2}, 2, 1, {8, .7, 1}, {9, 0, 16, 10}}};
    EXPECT_EQ(nms(r).kept.size(), 3u);
    auto result = nms(r, {.seams_only = true, .seam_cover = .8});
    EXPECT_EQ(result.kept, (std::vector<size_t>{0, 2}));
    ASSERT_EQ(result.suppressed.size(), 1u);
    EXPECT_EQ(result.suppressed.front().removed, 1u);
    EXPECT_DOUBLE_EQ(result.suppressed.front().iou, .4);
}

TEST(Nms, StrictThresholdTiesClassAndResourceLimits) {
    Region a{{1, 1}, 2, 4, {1, .8, 0}, {0, 0, 2, 2}};
    std::array r{a, a, a};
    r[1].bounds.x2 = 1;
    r[2].score.label = 2;
    EXPECT_EQ(nms(r).kept.size(), 3u);
    EXPECT_EQ(nms(r, {.iou = .49, .class_agnostic = true}).kept, (std::vector<size_t>{0}));
    EXPECT_EQ(nms(r, {.max_kept = 1}).limited.size(), 2u);
    r[1].origin.revision++;
    EXPECT_THROW((void)nms(r), std::invalid_argument);
}

TEST(Nms, RotatedOutlinesDoNotUseEnvelopeIoU) {
    std::array r{Region{{1, 1}, 0, 1, {1, .8, 1}, {0, 0, 2, 2}, {{{{0, 0}, {2, 0}, {0, 2}}, {}}}},
                 Region{{1, 1}, 0, 2, {1, .7, 1}, {0, 0, 2, 2}, {{{{2, 0}, {2, 2}, {0, 2}}, {}}}}};
    EXPECT_EQ(nms(r).kept.size(), 2u);
}

TEST(Nms, SparseTiesAndWitnessesUseTheOriginalRows) {
    Region a{{1, 1}, 2, 4, {1, .8, 0}, {0, 0, 2, 2}};
    auto b = a;
    b.bounds = {4, 4, 6, 6};
    std::array rows{Region{}, a, Region{}, a, b, a};
    std::array<size_t, 2> skip{0, 2};
    auto result = nms_except(rows, skip, {.max_kept = 2});
    EXPECT_EQ(result.kept, (std::vector<size_t>{1, 4}));
    EXPECT_EQ(result.limited, (std::vector<size_t>{5}));
    ASSERT_EQ(result.suppressed.size(), 1u);
    EXPECT_EQ(result.suppressed[0].kept, 1u);
    EXPECT_EQ(result.suppressed[0].removed, 3u);
    EXPECT_DOUBLE_EQ(result.suppressed[0].iou, 1);
    std::array pair{a, a};
    EXPECT_TRUE(nms_except(pair, std::array<size_t, 2>{0, 1}).kept.empty());
    for (auto invalid : {std::array<size_t, 2>{0, 0}, {1, 0}, {0, 2}}) {
        EXPECT_THROW((void)nms_except(pair, invalid), std::invalid_argument);
    }
}

TEST(Nms, SparseNonmonotoneScoresSelectEarliestHighestRow) {
    Region box{{1, 2}, 1, 1, {8, .3, 1}, {0, 0, 10, 10}};
    std::array rows{box, box, box, box, box};
    rows[1].score.value = 1;
    rows[2].score.value = .8;
    rows[3].score.value = .8;
    rows[4].bounds = {20, 20, 25, 25};
    const std::array<size_t, 1> excluded{1};
    const auto result = nms_except(rows, excluded);
    EXPECT_EQ(result.kept, (std::vector<size_t>{2, 4}));
    ASSERT_EQ(result.suppressed.size(), 2u);
    EXPECT_EQ(result.suppressed[0].removed, 3u);
    EXPECT_EQ(result.suppressed[1].removed, 0u);
    EXPECT_EQ(result.suppressed[1].kept, 2u);
    EXPECT_THROW((void)nms_except(rows, excluded, {.max_candidates = 4}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)nms_except(rows, excluded, {}, stop.get_token()), std::runtime_error);
}
} // namespace didpix::predict
