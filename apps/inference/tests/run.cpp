#include <didpix/apps/inference/run.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Run, SavedNegativeHasIdentityWithoutInventedTiming) {
    auto b = test::saved({});
    EXPECT_TRUE(b.predictions.at(0).regions.empty());
    EXPECT_EQ(b.keys.at(0).ordinal, 7u);
    EXPECT_FALSE(b.stages.at(Stage::execute));
}

TEST(Run, SavedRowsRequireTheSameClassMapSourceAndDecoder) {
    EXPECT_THROW((void)test::saved({test::region()}, {5, 2, 7}), std::invalid_argument);
    auto b = test::saved();
    auto profile = *b.profile;
    profile.recipe.output.axes = "BFN";
    EXPECT_THROW((void)restore(profile, test::schema(), b.keys, b.predictions),
                 std::invalid_argument);
    auto wrong = test::region();
    wrong.score.label = 8;
    EXPECT_THROW((void)test::saved({wrong}), std::invalid_argument);
    EXPECT_THROW((void)test::saved({test::region(.2)}), std::invalid_argument);
}

TEST(Run, SavedGeometryMustRemainInItsSourceSupport) {
    auto row = test::region();
    row.bounds.x2 = 21;
    EXPECT_THROW((void)test::saved({row}), std::invalid_argument);
    auto b = test::saved();
    auto profile = *b.profile;
    profile.recipe.detector.head.top = 2;
    EXPECT_THROW((void)restore(profile, test::schema(), b.keys, b.predictions),
                 std::invalid_argument);
}
} // namespace didpix::apps::inference
