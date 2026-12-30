#include <didpix/apps/playground/recipe.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Recipe, EditsKeepStableIdsAndOriginalRevision) {
    Recipe original({1, 7}, {{5, Effect{pipe::Blur{3}}}, {3, Warp{pipe::Resize{}, 8, 4}}});
    auto changed = original.move(3, 0).enable(5, false).adjust(3, Warp{pipe::Resize{}, 4, 2});
    EXPECT_EQ(changed.version().revision, 10u);
    EXPECT_EQ(changed.index(3), 0u);
    EXPECT_FALSE(changed.steps()[1].enabled);
    EXPECT_TRUE(original.steps()[0].enabled);
    EXPECT_TRUE(original.same(original.move(5, 0)));
    EXPECT_FALSE(changed.same(original));
    auto next = changed.erase(3).insert(1, {8, Effect{pipe::Equalize{}}});
    EXPECT_EQ(next.index(8), 1u);
}

TEST(Recipe, RejectAmbiguousOrUnboundedEdits) {
    Step blur{1, Effect{pipe::Blur{3}}};
    EXPECT_THROW((void)Recipe({}, {blur, blur}), std::invalid_argument);
    Recipe r({1, UINT64_MAX}, {blur}, 1);
    EXPECT_THROW((void)r.insert(0, blur), std::length_error);
    EXPECT_THROW((void)r.erase(1), std::overflow_error);
    EXPECT_THROW((void)r.move(1, 1), std::out_of_range);
}

} // namespace didpix::apps::playground
