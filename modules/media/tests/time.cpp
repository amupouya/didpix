#include <didpix/media/time.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Time, VariableRateGapAndDuplicateTimestamps) {
    Stamp frames[]{{-1, 2, true}, {1}, {1}, {}, {7, 1, true}};
    Timeline t({1, 1000}, frames);
    EXPECT_EQ(t.seek(4000000)->ordinal, 1u);
    EXPECT_EQ(t.seek(4000000, Seek::next)->anchor, 4u);
    EXPECT_FALSE(t.seek(4000000, Seek::previous, 2999999));
    EXPECT_FALSE(t.seek(0, Seek::exact));
    EXPECT_EQ(t.window(-1000000, 7000000).size(), 3u);
    EXPECT_EQ(t.frames().size(), 5u);
    EXPECT_FALSE(t.seek(INT64_MIN, Seek::previous));
}

TEST(Time, RejectUnmarkedDiscontinuity) {
    Stamp frames[]{{5}, {4}};
    EXPECT_THROW((void)Timeline({}, frames), std::invalid_argument);
    EXPECT_THROW((void)Timeline({}, frames, {.records = 1}), std::length_error);
    Timeline empty({}, {});
    EXPECT_FALSE(empty.seek(1));
}

} // namespace didpix::media
