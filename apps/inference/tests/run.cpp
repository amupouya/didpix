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

TEST(Run, UnorderedSavedIdsRetainFrameOrderAndMustStillBeUnique) {
    auto b = test::saved();
    auto item = b.predictions.front();
    auto next = item;
    next.id = 4;
    auto last = item;
    last.id = 2;
    std::vector<Key> keys(3, b.keys.front());
    const auto restored = restore(*b.profile, test::schema(), keys, {item, next, last});
    EXPECT_EQ(restored.predictions[1].id, 4u);
    EXPECT_EQ(restored.predictions[2].id, 2u);
    EXPECT_THROW((void)restore(*b.profile, test::schema(), keys, {item, next, item}),
                 std::invalid_argument);
}

} // namespace didpix::apps::inference
