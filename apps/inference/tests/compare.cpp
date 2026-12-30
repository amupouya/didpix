#include <didpix/apps/inference/compare.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::inference {

TEST(Compare, ThresholdAloneChangesOnlyTheFinalStage) {
    auto a = test::saved(), b = test::saved();
    auto result = compare(a, b, {.confidence = .8});
    EXPECT_EQ(result.states[0], State::unknown);
    EXPECT_EQ(result.states[2], State::equal);
    EXPECT_EQ(result.first_observed, Boundary::selected);
    EXPECT_EQ(result.selected_changes, (std::vector<size_t>{0}));
}

TEST(Compare, TolerancesNeverExcuseMismatchedFrames) {
    auto a = test::saved(), b = test::saved({test::region(.751)});
    EXPECT_EQ(compare(a, b).first_observed, Boundary::decoded);
    EXPECT_FALSE(compare(a, b, {}, {}, {.absolute = .002}).first_observed);
    b.keys[0].ordinal++;
    EXPECT_THROW((void)compare(a, b), std::invalid_argument);
    EXPECT_THROW((void)compare(a, a, {}, {}, {.absolute = -1}), std::invalid_argument);
}

TEST(Compare, SharedKeysCannotHideAnUnrelatedSource) {
    auto a = test::saved({}), b = test::saved({}, {3, 8, 7, 10});
    b.keys = a.keys;
    EXPECT_THROW((void)compare(a, b), std::invalid_argument);
}
} // namespace didpix::apps::inference
