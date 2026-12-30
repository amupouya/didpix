#include <didpix/apps/review/rank.hpp>
#include <gtest/gtest.h>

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
