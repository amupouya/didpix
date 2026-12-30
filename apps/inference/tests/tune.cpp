#include <didpix/apps/inference/tune.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Tune, ClassOverrideIncludesEqualityAndPreservesWitnessIndices) {
    auto b = test::saved({test::region(.3), test::region(.7), test::region(.9)});
    auto d = tune(*b.profile, b.predictions[0].regions, {.confidence = .8, .classes = {{7, .7}}});
    EXPECT_EQ(d.below, (std::vector<size_t>{0}));
    EXPECT_EQ(d.selection.kept, (std::vector<size_t>{2}));
    EXPECT_EQ(d.selection.suppressed.at(0).removed, 1u);
    EXPECT_EQ(d.selection.suppressed[0].kept, 2u);
}

TEST(Tune, RetainedRowsCannotSupportAnUnobservedLowerThreshold) {
    auto b = test::saved({});
    EXPECT_THROW((void)tune(*b.profile, {}, {.confidence = .2}), std::invalid_argument);
    EXPECT_THROW((void)tune(*b.profile, {}, {.classes = {{19, .6}}}), std::invalid_argument);
    EXPECT_TRUE(tune(*b.profile, {}).selection.kept.empty());
}

} // namespace didpix::apps::inference
