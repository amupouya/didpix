#include <didpix/eval/curve.hpp>
#include <gtest/gtest.h>

#include <array>
#include <algorithm>

namespace didpix::eval {
TEST(Curve, PrecisionEnvelopeAndRecallGrid) {
    std::array p{Prediction{{1, 4}, 1, .9}, Prediction{{1, 5}, 1, .8}, Prediction{{1, 6}, 1, .7},
                 Prediction{{1, 7}, 2, .6}};
    std::array r{Truth{{1, 10}, 1}, Truth{{1, 11}, 1}};
    auto similarity = [](size_t i, size_t j) { return i == 2 * j ? .6 : 0.; };
    auto g = evaluate(p, r, similarity, std::array{.5, .75});
    EXPECT_DOUBLE_EQ(*g.levels[0].summary.map.value, 5. / 6);
    EXPECT_EQ(g.levels[0].summary.classes.at(2).ap.reason, Missing::no_references);
    EXPECT_DOUBLE_EQ(*g.map.value, 5. / 12);
    auto m = summarize(match(p, r, similarity), Interpolation::recall_101);
    EXPECT_DOUBLE_EQ(*m.map.value, (51 + 50 * 2. / 3) / 101);
}

TEST(Curve, TiedThresholdsAreAtomicAndMissingClassesAreExplicit) {
    std::array p{Prediction{{1, 1}, 3, .4}, Prediction{{1, 2}, 3, .4}};
    std::array r{Truth{{1, 9}, 3}, Truth{{2, 1}, 4}};
    auto sim = [](auto, auto) { return 1.; };
    auto s = summarize(match(p, r, sim));
    auto &c = s.classes.at(3);
    ASSERT_EQ(c.points.size(), 1u);
    EXPECT_EQ(c.points[0].counts, (Counts{1, 1, 0}));
    EXPECT_EQ(s.map.value, .5);
    EXPECT_EQ(s.classes.at(4).ap.value, 0);
    EXPECT_THROW((void)evaluate(p, r, sim, std::array{.5, .5}), std::invalid_argument);
}

TEST(Curve, AllSixPredictionHitPatternsMatchIndependentRecallScan) {
    // Enumerate every ordering of hits and extras. Each prediction belongs
    // to a distinct sample. One additional reference is always missed.
    for (unsigned bits = 0; bits < 64; ++bits) {
        std::vector<Prediction> p;
        std::vector<Truth> r{{{7, 1}, 2}};
        for (unsigned i = 0; i < 6; ++i) {
            p.push_back({{i, 1}, 2, 1. - i * .125});
            if (bits & (1u << i)) {
                r.push_back({{i, 2}, 2});
            }
        }
        auto result = match(p, r, [](size_t, size_t) { return 1.; });
        // Brute force the best attainable precision independently at each tick.
        double sum = 0;
        for (unsigned tick = 0; tick <= 100; ++tick) {
            unsigned hits = 0;
            double best = 0;
            for (unsigned i = 0; i < 6; ++i) {
                hits += (bits >> i) & 1u;
                if (100 * hits >= tick * r.size()) {
                    best = std::max(best, double(hits) / (i + 1));
                }
            }
            sum += best;
        }
        auto measured = summarize(result, Interpolation::recall_101);
        ASSERT_TRUE(measured.map.value);
        EXPECT_NEAR(*measured.map.value, sum / 101, 1e-14) << bits;
    }
}
} // namespace didpix::eval
