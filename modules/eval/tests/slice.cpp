#include <didpix/eval/slice.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Slice, RetainsEmptyFramesAndOriginalObjectsAtHalfOpenBounds) {
    std::array samples{Sample{1, 8, 7}, Sample{2, 8, 7}, Sample{3, 5, 7}};
    std::array refs{Truth{{1, 42}, 1}, Truth{{1, 45}, 1}, Truth{{3, 42}, 1}};
    std::array p{Prediction{{1, 77}, 1, .9}, Prediction{{1, 78}, 1, .8}};
    auto m = match(p, refs, [](size_t i, size_t j) { return !i && !j ? 1. : 0.; });
    Sizes sizes{{{{1, 78}, 5}}, {{{1, 42}, 10}, {{1, 45}, 2}}};
    auto s =
        slice(m, samples, {.scene = 8, .source = 7, .label = 1, .size = std::pair{2., 10.}}, sizes);
    EXPECT_EQ(s.counts, (Counts{0, 1, 1}));
    EXPECT_EQ(s.samples, (std::vector<Id>{1, 2}));
    ASSERT_EQ(s.events.size(), 2u);
    EXPECT_EQ(m.events[s.events[1]].reference->key.object, 45u);
}

TEST(Slice, MissingMetadataIsNotSilentlyDropped) {
    std::array refs{Truth{{1, 42}, 1}};
    auto m = match({}, refs, [](auto, auto) { return 0.; });
    EXPECT_THROW((void)slice(m, {}), std::out_of_range);
    std::array samples{Sample{1, 8, 7}, Sample{1, 8, 7}};
    EXPECT_THROW((void)slice(m, samples), std::invalid_argument);
}
} // namespace didpix::eval
