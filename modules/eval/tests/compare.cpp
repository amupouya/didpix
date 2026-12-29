#include <didpix/eval/compare.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Compare, CorrectedLabelsKeepTheModelAndExposeOriginalMiss) {
    std::array samples{Sample{1, 1, 7}, Sample{2, 1, 7}};
    Versions a{1, 2, 3, 4, "box-iou", "camera", "px", "visible"}, b = a;
    b.labels++;
    auto score = [](auto, auto) { return 1.; };
    auto old = match({}, std::array{Truth{{1, 77}, 1}}, score), now = match({}, {}, score);
    auto d = compare({a, samples, old}, {b, samples, now});
    EXPECT_EQ(d.change, Change::labels);
    ASSERT_EQ(d.evidence.size(), 1u);
    auto i = d.evidence[0].old_errors.at(0);
    EXPECT_EQ(old.events[i].reference->key.object, 77u);
    EXPECT_EQ(d.after.recall.reason, Missing::no_references);
    b.model++;
    EXPECT_THROW((void)compare({a, samples, old}, {b, samples, now}), std::invalid_argument);
}

TEST(Compare, FixedPopulationAndProtocolRequired) {
    Versions a{1, 2, 3, 4, "box-iou", "camera", "px", "visible"}, b = a;
    b.model++;
    auto m = match({}, {}, [](auto, auto) { return 0.; });
    auto other = m;
    other.protocol.overlap = .9;
    EXPECT_EQ(compare({a, {}, m}, {b, {}, m}).change, Change::model);
    EXPECT_THROW((void)compare({a, {}, m}, {b, {}, other}), std::invalid_argument);
    std::array samples{Sample{1, 1, 7}};
    EXPECT_THROW((void)compare({a, samples, m}, {b, {}, m}), std::invalid_argument);
}
} // namespace didpix::eval
