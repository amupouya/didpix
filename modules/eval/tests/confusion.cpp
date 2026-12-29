#include <didpix/eval/confusion.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Confusion, VoidAndAbstentionKeepDifferentCounts) {
    std::array rows{Observation{1, 35, 0, 0}, Observation{1, 91, 0, 8}, Observation{2, 8, 8, {}},
                    Observation{3, 2, 4, 0, true}};
    auto r = confusion(rows, 1);
    EXPECT_EQ(r.micro, (Counts{1, 1, 2}));
    EXPECT_EQ(r.samples, 3u);
    EXPECT_EQ(r.classes.at(8), (Counts{0, 1, 1}));
    EXPECT_EQ(r.classes.size(), 2u);
    EXPECT_EQ(r.cells.at({8, {}}), 1u);
    EXPECT_EQ(r.errors.at(0).element, 91u);
    EXPECT_EQ(r.omitted, 1u);
    EXPECT_DOUBLE_EQ(*r.mean_iou.value, .25);
    EXPECT_DOUBLE_EQ(*r.accuracy.value, 1. / 3);
}

TEST(Confusion, SparseIdsAndEmptySelection) {
    EXPECT_EQ(confusion({}).accuracy.reason, Missing::no_samples);
    std::vector<Observation> rows(4096, {42, 2, UINT64_MAX, UINT64_MAX});
    auto r = confusion(rows);
    EXPECT_EQ(r.cells.size(), 1u);
    EXPECT_EQ(r.accuracy.value, 1);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)confusion(rows, 1, stop.get_token()), std::runtime_error);
}
} // namespace didpix::eval
