#include <didpix/apps/review/rank.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::apps::review {

TEST(Rank, TiesMissingAndFrozenRows) {
    std::vector<Sample> samples;
    for (unsigned i = 0; i < 6; ++i) {
        samples.push_back({{{1, i}, 1}, 2, 1, Partition::train, true});
    }
    samples[4].source = 2;
    samples[5].locked = true;
    Scope scope({1, 1}, samples);
    Evidence rows[]{{samples[0].ref, {.1, .9, {}}},
                    {samples[1].ref, {.3, .1, {}}},
                    {samples[2].ref, {.3, {}, {}}},
                    {samples[4].ref, {.1, {}, {}}},
                    {samples[5].ref, {1, 1, 1}}};
    auto r = rank(scope, rows);
    EXPECT_DOUBLE_EQ(*r[0].priority, .5);
    EXPECT_DOUBLE_EQ(*r[1].priority, .375);
    EXPECT_DOUBLE_EQ(*r[2].priority, .75);
    EXPECT_FALSE(r[3].priority);
    EXPECT_EQ(r[4].priority, .5);
    EXPECT_FALSE(r[5].raw[0]);
}

TEST(Rank, ShuffledPartialEvidenceResumesCanonicalOrderAndChecksRevisions) {
    std::vector<Sample> samples;
    for (unsigned i = 0; i < 10; ++i) {
        samples.push_back({{{1, i}, 8}, 2, 1, Partition::train, true});
    }
    Scope scope({1, 1}, samples);
    Evidence rows[]{{samples[7].ref, {.6, {}, {}}},
                    {samples[8].ref, {.8, {}, {}}},
                    {samples[1].ref, {.1, {}, {}}},
                    {samples[2].ref, {.1, {}, {}}}};
    auto scores = rank(scope, rows);
    EXPECT_EQ(scores[1].percentile[0], 1. / 6);
    EXPECT_EQ(scores[2].percentile[0], 1. / 6);
    EXPECT_EQ(scores[7].percentile[0], 2. / 3);
    EXPECT_EQ(scores[8].percentile[0], 1);
    EXPECT_FALSE(scores[0].priority);
    ++rows[1].ref.revision;
    EXPECT_THROW((void)rank(scope, rows), std::invalid_argument);
    rows[1].ref = samples[2].ref;
    EXPECT_THROW((void)rank(scope, rows), std::invalid_argument);
}

TEST(Rank, CompareShuffledCohortsWithIndependentPairCounts) {
    std::vector<Sample> samples;
    std::vector<Evidence> input;
    for (unsigned i = 0; i < 253; ++i) {
        data::Ref ref{{1, i}, 8};
        samples.push_back({ref, i % 3, i % 5, Partition::train, true});
        Signals signals{};
        for (size_t k = 0; k < signals.size(); ++k) {
            if ((i + k) % 4) {
                signals[k] = double((i + k * 3) % 7) / 8;
            }
        }
        input.push_back({ref, signals});
    }
    Scope scope({1, 1}, samples);
    std::reverse(input.begin(), input.end());
    auto scores = rank(scope, input);
    std::reverse(input.begin(), input.end());
    for (size_t i = 0; i < input.size(); ++i) {
        for (size_t k = 0; k < 3; ++k) {
            auto v = input[i].values[k];
            if (!v) {
                EXPECT_FALSE(scores[i].percentile[k]);
                continue;
            }
            size_t less = 0, equal = 0, peers = 0;
            for (size_t j = 0; j < input.size(); ++j) {
                auto u = input[j].values[k];
                if (i != j && u && samples[i].category == samples[j].category &&
                    samples[i].source == samples[j].source) {
                    ++peers;
                    less += *u < *v;
                    equal += *u == *v;
                }
            }
            EXPECT_EQ(scores[i].percentile[k], peers ? (less + .5 * equal) / peers : .5);
        }
    }
}

TEST(Rank, RejectAmbiguousAndMalformedEvidence) {
    Sample sample{{{1, 1}, 1}, 1, 2, Partition::train, true};
    Scope scope({1, 1}, {&sample, 1});
    Evidence rows[]{{sample.ref, {1, 1, 1}}, {sample.ref, {}}};
    EXPECT_THROW((void)rank(scope, rows), std::invalid_argument);
    rows[0].values[1] = -1;
    EXPECT_THROW((void)rank(scope, {rows, 1}), std::invalid_argument);
    EXPECT_THROW((void)rank(scope, {}, {1, {0, 0, 0}}), std::invalid_argument);
}

} // namespace didpix::apps::review
