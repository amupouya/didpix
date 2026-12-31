#include <didpix/predict/nms.hpp>
#include <gtest/gtest.h>

#include <array>
#include <algorithm>

namespace didpix::predict {
TEST(Nms, RetuningKeepsOriginalIndicesAndRejectsMissingEvidence) {
    Classes c(ann::Schema(1, {{8, "a"}}), {{8, .3}}, Activation::probability);
    std::array r{Region{{1, 2}, 1, 1, {8, .3, 0}, {0, 0, 10, 10}},
                 Region{{1, 2}, 2, 0, {8, .8, 0}, {0, 0, 10, 10}},
                 Region{{1, 2}, 2, 1, {8, .9, 0}, {0, 0, 10, 10}}};
    auto result = retune(c, r, {.confidence = .9, .classes = {{8, .8}}});
    EXPECT_EQ(result.below, (std::vector<size_t>{0}));
    EXPECT_EQ(result.selection.kept, (std::vector<size_t>{2}));
    EXPECT_EQ(result.selection.suppressed.at(0).removed, 1u);
    EXPECT_THROW((void)retune(c, {}, {.confidence = .2}), std::invalid_argument);
    EXPECT_THROW((void)retune(c, {}, {.classes = {{4, .8}}}), std::invalid_argument);
}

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

namespace {
// Independent greedy reference for integer-coordinate rectangles.
// Rank ties retain source order. No production overlap or grid helpers.
Selection brute_force(const std::vector<Region> &rows, const std::vector<size_t> &skip,
                      Suppression policy) {
    std::vector<size_t> order;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!std::binary_search(skip.begin(), skip.end(), i)) {
            order.push_back(i);
        }
    }
    std::stable_sort(order.begin(), order.end(),
                     [&](size_t i, size_t j) { return rows[i].score.value > rows[j].score.value; });
    auto area = [](geo::XYXY box) { return (box.x2 - box.x1) * (box.y2 - box.y1); };
    Selection result;
    for (auto i : order) {
        if (result.kept.size() == policy.max_kept) {
            result.limited.push_back(i);
            continue;
        }
        const auto a = rows[i].bounds;
        bool accepted = true;
        for (auto j : result.kept) {
            const bool seam = rows[i].tile != rows[j].tile;
            if ((policy.seams_only && !seam) ||
                (!policy.class_agnostic && rows[i].score.label != rows[j].score.label)) {
                continue;
            }
            const auto b = rows[j].bounds;
            const double w = std::min(a.x2, b.x2) - std::max(a.x1, b.x1);
            const double h = std::min(a.y2, b.y2) - std::max(a.y1, b.y1);
            const double shared = std::max(w, 0.) * std::max(h, 0.);
            const double iou = shared / (area(a) + area(b) - shared);
            if (iou > policy.iou || (seam && policy.seam_cover &&
                                     shared > *policy.seam_cover * std::min(area(a), area(b)))) {
                result.suppressed.push_back({j, i, iou});
                accepted = false;
                break;
            }
        }
        if (accepted) {
            result.kept.push_back(i);
        }
    }
    return result;
}
} // namespace

TEST(Nms, SpatialIndexPreservesEveryWitnessAcrossScalesSeamsTiesAndSkips) {
    std::vector<Region> rows;
    std::vector<size_t> skip;
    for (size_t i = 0; i < 2048; ++i) {
        const auto k = i % 743;
        const double x = static_cast<double>((k * 73) % 512) - 256;
        const double y = static_cast<double>((k * 41) % 401) - 200;
        const double side = i % 19 == 0 ? 240 : 8 + k % 24;
        rows.push_back(
            {{4, 5}, i % 5, i, {k % 3, double(i % 11) / 11, 0}, {x, y, x + side, y + side}});
        if (i % 31 == 0) {
            skip.push_back(i);
            rows.back().bounds = {};
        }
    }
    for (const auto policy :
         {Suppression{.max_kept = 2048},
          Suppression{.iou = .25, .class_agnostic = true, .seam_cover = .5, .max_kept = 2048},
          Suppression{.seams_only = true, .seam_cover = .75, .max_kept = 512}}) {
        const auto expected = brute_force(rows, skip, policy);
        const auto actual = nms_except(rows, skip, policy);
        EXPECT_EQ(actual.kept, expected.kept);
        EXPECT_EQ(actual.limited, expected.limited);
        ASSERT_EQ(actual.suppressed.size(), expected.suppressed.size());
        for (size_t i = 0; i < actual.suppressed.size(); ++i) {
            EXPECT_EQ(actual.suppressed[i].kept, expected.suppressed[i].kept);
            EXPECT_EQ(actual.suppressed[i].removed, expected.suppressed[i].removed);
            EXPECT_DOUBLE_EQ(actual.suppressed[i].iou, expected.suppressed[i].iou);
        }
    }
}

TEST(Nms, UnitThresholdNeverSuppressesEvenIdenticalBoxes) {
    Region box{{1, 1}, 0, 0, {1, 1, 1}, {0, 0, 1, 1}};
    std::vector<Region> rows(256, box);
    for (size_t i = 0; i < rows.size(); ++i) {
        rows[i].tile = i;
    }
    const auto out = nms(rows, {.iou = 1, .seam_cover = 1});
    EXPECT_EQ(out.kept.size(), rows.size());
    EXPECT_TRUE(out.suppressed.empty());
}

TEST(Nms, LargeAndSmallSurvivorsCompeteInOriginalOrder) {
    std::vector<Region> rows;
    for (size_t i = 0; i < 128; ++i) {
        const double x = 4.0 * i;
        rows.push_back({{1, 1}, 0, i, {1, 1, 1}, {x, 0, x + 1, 1}});
    }
    rows.push_back({{1, 1}, 0, 128, {1, 1, 1}, {-1, -1, 513, 2}});
    rows.push_back({{1, 1}, 1, 129, {1, 1, 1}, {384, 0, 385, 1}});
    rows.push_back({{1, 1}, 1, 130, {1, 1, 1}, {386, 0, 387, 1}});
    const auto out = nms(rows, {.seams_only = true, .seam_cover = .9});
    ASSERT_EQ(out.suppressed.size(), 2u);
    EXPECT_EQ(out.suppressed[0].kept, 96u);
    EXPECT_EQ(out.suppressed[1].kept, 128u);
}

TEST(Nms, BoxVotesPreserveRankAndUseOnlySameClassWitnesses) {
    Region a{{1, 1}, 2, 4, {1, .75, 0}, {0, 0, 10, 10}};
    auto b = a;
    b.score.value = .25;
    b.tile = 3;
    b.bounds = {2, 0, 12, 10};
    auto other = b;
    other.score.label = 2;
    auto far = a;
    far.bounds = {50, 0, 60, 10};
    std::array r{b, far, a, other};
    auto picked = nms(r, {.class_agnostic = true});
    auto out = voted_boxes(r, picked, 2. / 3);
    ASSERT_EQ(out.size(), 2u);
    EXPECT_EQ(out[0].bounds, far.bounds);
    EXPECT_EQ(out[1].bounds, (geo::XYXY{.5, 0, 10.5, 10}));
    EXPECT_EQ(out[1].tile, 2u);
    EXPECT_EQ(out[1].row, 4u);
    EXPECT_EQ(out[1].score.value, .75);
    EXPECT_EQ(voted_boxes(r, picked, .7)[1].bounds, a.bounds);
    EXPECT_EQ(r[2].bounds, a.bounds);
}

TEST(Nms, BoxVotesRejectBrokenWitnessesAndRespectZeroWeight) {
    Region a{{1, 1}, 0, 0, {1, 0, 0}, {0, 0, 2, 2}};
    std::array r{a, a, a};
    auto sel = nms(r);
    EXPECT_EQ(voted_boxes(r, sel, 1).at(0).bounds, a.bounds);
    EXPECT_TRUE(voted_boxes({}, {}, 0).empty());
    EXPECT_THROW((void)voted_boxes(r, sel, -1), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)voted_boxes(r, sel, .5, stop.get_token()), std::runtime_error);
    auto bad = sel;
    bad.suppressed[1] = bad.suppressed[0];
    EXPECT_THROW((void)voted_boxes(r, bad, 0), std::invalid_argument);
    bad = sel;
    bad.suppressed[0].kept = 7;
    EXPECT_THROW((void)voted_boxes(r, bad, 0), std::invalid_argument);
    r[1].origin.revision++;
    EXPECT_THROW((void)voted_boxes(r, sel, 0), std::invalid_argument);
    r[1] = a;
    r[1].outline.push_back({});
    EXPECT_THROW((void)voted_boxes(r, sel, 0), std::invalid_argument);
}
} // namespace didpix::predict
