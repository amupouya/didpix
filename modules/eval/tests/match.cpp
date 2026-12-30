#include <didpix/eval/match.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Match, PositivePrecedesCrowdAndIgnoreIsSingleUse) {
    std::array refs{Truth{{1, 2}, 1, Use::crowd}, Truth{{1, 9}, 1}, Truth{{1, 8}, 2, Use::ignore}};
    std::array p{Prediction{{1, 1}, 1, .9}, Prediction{{1, 2}, 1, .8}, Prediction{{1, 3}, 1, .7},
                 Prediction{{1, 4}, 2, .6}, Prediction{{1, 5}, 2, .5}};
    auto r = match(p, refs, [](size_t, size_t j) { return j == 1 ? .5 : 1.; });
    EXPECT_EQ(r.counts, (Counts{1, 1, 0}));
    EXPECT_EQ(r.events[0].reference->key.object, 9u);
    EXPECT_EQ(r.events[2].status, Status::ignored);
    EXPECT_EQ(r.events[4].status, Status::extra);
}

TEST(Match, StableTiesFilteringAndClassIsolation) {
    std::array refs{Truth{{1, 2}, 1}, Truth{{2, 2}, 1}};
    std::array p{Prediction{{1, 9}, 1, .6}, Prediction{{1, 1}, 1, .6}, Prediction{{2, 9}, 1, .2},
                 Prediction{{1, 4}, 2, .5}};
    auto score = [](auto, auto) { return .5; };
    auto r = match(p, refs, score, {.confidence = .5, .max_detections = 1, .ties = Tie::identity});
    EXPECT_EQ(r.counts, (Counts{1, 1, 1}));
    EXPECT_EQ(r.events[0].predicted->key.object, 1u);
    EXPECT_EQ(r.events[1].status, Status::limited);
    EXPECT_EQ(r.events[3].status, Status::below);
    EXPECT_EQ(r.events.back().reference->key.sample, 2u);
    EXPECT_EQ(match(p, refs, score).events.front().predicted->key.object, 9u);
    EXPECT_THROW((void)match(p, refs, score, {.max_pairs = 0}), std::length_error);
    p[0] = p[1];
    EXPECT_THROW((void)match(p, refs, score), std::invalid_argument);
}

TEST(Match, EmptyAndOutOfRangeSimilarity) {
    auto bad = [](auto, auto) { return 1.01; };
    EXPECT_EQ(match({}, {}, bad).samples, 0u);
    EXPECT_THROW(
        (void)match(std::array{Prediction{{1, 9}, 1, 1}}, std::array{Truth{{1, 1}, 1}}, bad),
        std::invalid_argument);
}

TEST(Match, SweepReusesScoresButReassignsReferencesAtEachThreshold) {
    std::array r{Truth{{1, 2}, 1}};
    std::array p{Prediction{{1, 8}, 1, .9}, Prediction{{1, 9}, 1, .7}};
    size_t calls = 0;
    auto quality = [&](size_t i, size_t) {
        ++calls;
        return i ? .8 : .6;
    };
    std::vector<Id> winners;
    sweep(p, r, quality, {}, std::array{.5, .7, .75}, [&](Matches &&result) {
        for (auto &e : result.events) {
            if (e.status == Status::hit) {
                winners.push_back(e.predicted->key.object);
            }
        }
    });
    EXPECT_EQ(winners, (std::vector<Id>{8, 9, 9}));
    EXPECT_EQ(calls, 2u);
    calls = 0;
    EXPECT_THROW(sweep(p, r, quality, {}, std::array{.5, .4}, [](Matches &&) {}),
                 std::invalid_argument);
    EXPECT_EQ(calls, 0u);
}

TEST(Match, CountsUnionIncludingExcludedSamplesAndRejectsCrossClassDuplicates) {
    std::array refs{Truth{{8, 3}, 3}, Truth{{1, 4}, 1}, Truth{{8, 2}, 1}};
    std::array p{Prediction{{1, 1}, 1, .9}, Prediction{{8, 2}, 1, .8}, Prediction{{9, 1}, 1, .2}};
    size_t calls = 0;
    auto score = [&](size_t i, size_t j) {
        ++calls;
        EXPECT_EQ(p[i].key.sample, refs[j].key.sample);
        return 1.;
    };
    auto r = match(p, refs, score, {.confidence = .5});
    EXPECT_EQ(r.samples, 3u);
    EXPECT_EQ(r.counts, (Counts{2, 0, 1}));
    EXPECT_EQ(calls, 2u);
    calls = 0;
    refs.back().key = refs.front().key;
    EXPECT_THROW((void)match(p, refs, score), std::invalid_argument);
    refs.back().key = {8, 2};
    p.back().key = p.front().key;
    EXPECT_THROW((void)match(p, refs, score, {.confidence = .5}), std::invalid_argument);
    EXPECT_EQ(calls, 0u);
}

TEST(Match, IntervalFilteringKeepsLogicalBudgetButVisitsOnlyOverlappingColumns) {
    std::vector<Prediction> p;
    std::vector<Truth> r;
    constexpr size_t n = 2048;
    for (size_t i = 0; i < n; ++i) {
        p.push_back({{1, i}, 4, .9});
        r.push_back({{1, i}, 4});
    }
    size_t calls = 0;
    auto quality = [&](size_t i, size_t j) {
        ++calls;
        return i + j == n - 1 ? 1. : 0.;
    };
    auto left = [](size_t i) { return Interval{double(i), double(i + 1)}; };
    auto right = [&](size_t j) { return left(n - 1 - j); };
    Protocol policy{.max_detections = n, .max_pairs = n * n};
    auto result = match_intervals(p, r, quality, left, right, policy);
    ASSERT_EQ(result.events.size(), n);
    EXPECT_EQ(result.counts, (Counts{n, 0, 0}));
    EXPECT_EQ(calls, n);
    EXPECT_EQ(result.pairs, n * n);
    for (size_t i = 0; i < n; ++i) {
        ASSERT_TRUE(result.events[i].reference);
        EXPECT_EQ(result.events[i].reference->key.object, n - 1 - i);
    }
    auto unused = [](size_t) -> Interval { throw std::logic_error("unexpected index"); };
    auto single = match_intervals(std::span(p).first(1), r, quality, unused, unused, policy);
    EXPECT_EQ(single.counts.tp, 1u);
    EXPECT_EQ(single.pairs, n);
    EXPECT_EQ(calls, 2 * n);
    calls = 0;
    --policy.max_pairs;
    EXPECT_THROW((void)match_intervals(p, r, quality, left, right, policy), std::length_error);
    EXPECT_EQ(calls, 0u);
}

TEST(Match, PrefixMaximaTiesAndCrowdsAgreeWithExhaustiveScoring) {
    std::vector<Prediction> p;
    std::vector<Truth> refs;
    for (size_t i = 0; i < 128; ++i) {
        p.push_back({{2, i}, i % 2, i % 3 ? .8 : .9});
        refs.push_back({{2, 128 - i},
                        i % 2,
                        i % 9 == 0   ? Use::crowd
                        : i % 7 == 0 ? Use::ignore
                                     : Use::regular});
    }
    auto left = [](size_t i) { return Interval{double(i), double(i + 2)}; };
    auto right = [](size_t j) {
        const double x = (j * 47) % 128;
        return j < 4 ? Interval{-1, 200} : Interval{x, x + 3};
    };
    auto quality = [&](size_t i, size_t j) {
        auto a = left(i), b = right(j);
        return a.begin < b.end && b.begin < a.end ? .75 : 0.;
    };
    for (auto tie : {Tie::input, Tie::identity}) {
        for (auto threshold : {0., .75, .8}) {
            Protocol policy{.overlap = threshold, .max_detections = 60, .ties = tie};
            auto expected = match(p, refs, quality, policy);
            auto actual = match_intervals(p, refs, quality, left, right, policy);
            ASSERT_EQ(actual.events.size(), expected.events.size());
            EXPECT_EQ(actual.counts, expected.counts);
            EXPECT_EQ(actual.pairs, expected.pairs);
            for (size_t i = 0; i < expected.events.size(); ++i) {
                auto &a = expected.events[i], &b = actual.events[i];
                EXPECT_EQ(a.status, b.status);
                EXPECT_EQ(a.quality, b.quality);
                ASSERT_EQ(bool(a.reference), bool(b.reference));
                if (a.reference) {
                    EXPECT_EQ(a.reference->key, b.reference->key);
                }
            }
        }
    }
    auto invalid = [](size_t) { return Interval{1, 1}; };
    EXPECT_THROW((void)match_intervals(p, refs, quality, invalid, right), std::invalid_argument);
    EXPECT_THROW((void)match_intervals(p, refs, quality, left, invalid), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)match_intervals(p, refs, quality, left, right, {}, stop.get_token()),
                 std::runtime_error);
}

} // namespace didpix::eval
