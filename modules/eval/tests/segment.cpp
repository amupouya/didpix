#include <didpix/eval/segment.hpp>
#include <gtest/gtest.h>

namespace didpix::eval {
TEST(Segment, VoidVoxelsAreRemovedOnBothSides) {
    mask::Shape shape{5, 1, 2};
    mask::Runs a(shape, {{0, 0, 0, 3}, {1, 0, 0, 1}}), b(shape, {{0, 0, 1, 4}, {1, 0, 0, 1}}),
        ignore(shape, {{0, 0, 0, 1}, {1, 0, 0, 1}});
    auto out = segment(a, b, &ignore);
    EXPECT_EQ(out.counts, (Counts{2, 0, 1}));
    EXPECT_EQ(out.dice.value, .8);
    EXPECT_DOUBLE_EQ(similarity(a, b, Use::crowd), .75);
    EXPECT_THROW((void)segment(a, b, &ignore, 0), std::length_error);
}

TEST(Segment, NoForegroundHasNoIoU) {
    mask::Runs a({8, 8});
    EXPECT_EQ(segment(a, a).metrics.iou.reason, Missing::empty_union);
    EXPECT_THROW((void)similarity(a, a), std::invalid_argument);
    EXPECT_THROW((void)segment(a, mask::Runs({8, 7})), std::invalid_argument);
}
} // namespace didpix::eval
