#include <didpix/apps/splitter/random.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <numeric>

namespace didpix::apps::splitter {

TEST(SplitterRandom, FixedGeneratorSequenceAndEmptyInputs) {
    // The first three MT19937-64 draws for seed 42 select slots 2, 2 and 0.
    EXPECT_EQ(permutation(4, 42), (std::vector<size_t>{1, 0, 3, 2}));
    EXPECT_TRUE(permutation(0, 42).empty());
    EXPECT_EQ(permutation(1, 0), (std::vector<size_t>{0}));
}

TEST(SplitterRandom, EveryUnitOccursExactlyOnce) {
    auto order = permutation(4097, 321);
    EXPECT_EQ(order, permutation(4097, 321));
    EXPECT_NE(order, permutation(4097, 322));
    std::ranges::sort(order);
    for (size_t i = 0; i < order.size(); ++i) {
        ASSERT_EQ(order[i], i);
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)permutation(4, 42, {.stop = stop.get_token()}), data::Cancelled);
}
} // namespace didpix::apps::splitter
