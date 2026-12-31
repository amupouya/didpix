#include <didpix/apps/benchmark/workload.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Workload, PreservesOrderShapeBoundariesAndRealTail) {
    Workload w{"cloud", true, 42, {}};
    for (size_t i = 1; i <= 10001; ++i) {
        w.samples.push_back({i, 1, {2048, 3}, {1, 0, 2048, 8, 2, 48}});
    }
    auto layout = partition(w, 32);
    ASSERT_EQ(layout.batches.size(), 313u);
    EXPECT_EQ(layout.batches.back().count, 17u);
    EXPECT_EQ(layout.total.points, 20482048u);
    EXPECT_EQ(layout.total.occupied, 20002u);
    w.samples[1].shape = {1};
    auto split = partition(w, 32);
    EXPECT_EQ(split.batches.at(1).first, 1u);
    EXPECT_EQ(split.batches.at(2).first, 2u);
    EXPECT_EQ(split.shapes.at({1}), 1u);
}

TEST(Workload, InvalidCountersAndRepeatedIdentity) {
    Workload w{"test", false, 0, {{1, 1, {4}}, {1, 1, {4}}}};
    EXPECT_THROW((void)partition(w, 1), std::invalid_argument);
    w.samples.back().id = 2;
    EXPECT_THROW((void)partition(w, 1, 1), std::length_error);
    w.samples.back().units.occupied = 1;
    EXPECT_THROW((void)partition(w, 1), std::invalid_argument);
    EXPECT_THROW((void)(Units{UINT64_MAX} + Units{1}), std::overflow_error);
}
} // namespace didpix::apps::benchmark
