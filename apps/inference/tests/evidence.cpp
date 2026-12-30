#include <didpix/apps/inference/evidence.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Evidence, NegativeFramesRetainAnExplicitDecisionAndProfile) {
    auto b = test::saved({});
    Pin pin{b.keys[0], {1, 2, 3, 4, 5, 6, 7, 8}, "model"};
    b.stages.record(Stage::execute, Duration(43));
    Evidence e(std::move(b), {pin});
    EXPECT_EQ(e.size(), 1u);
    EXPECT_EQ(e.profile().recipe.channels.size(), 2u);
    EXPECT_TRUE(e.decision(0).selection.kept.empty());
    EXPECT_EQ(std::get<Batch>(e.delivery()).stages.work(), Duration(43));
    EXPECT_THROW((void)e.rows(1), std::out_of_range);
}

TEST(Evidence, RejectsChangedModelOrFrameBeforeRecording) {
    auto b = test::saved();
    Pin pin{b.keys[0], {1, 2, 3, 4, 5, 6, 7, 8}, "wrong"};
    EXPECT_THROW((void)Evidence(b, {pin}), std::invalid_argument);
    pin.digest = "model";
    pin.key.ordinal++;
    EXPECT_THROW((void)Evidence(b, {pin}), std::invalid_argument);
    EXPECT_THROW((void)Evidence(b, {}), std::invalid_argument);
}

} // namespace didpix::apps::inference
