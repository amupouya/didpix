#include <didpix/apps/autolabel/profile.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
TEST(Profile, TextHasAnOrderedVocabularyAndNoImplicitRemoteFallback) {
    ann::Schema schema(1, {{7, "cat"}, {8, "dog"}});
    Spec s{Route::local, Task::classify, 2, 3, 4, "weights", "cpu", "rgb", "NHWC", {{7}, {8}}};
    s.prompts.text = true;
    EXPECT_THROW((void)Profile(s, schema), std::invalid_argument);
    s.vocabulary = {"cat", "dog"};
    Profile p(s, schema);
    std::swap(s.channels[0], s.channels[1]);
    EXPECT_THROW(p.check(s.digest, s.channels, s.activation), std::invalid_argument);
    s.route = Route::hosted;
    EXPECT_THROW((void)Profile(s, schema), std::invalid_argument);
    s.endpoint = "explicit";
    s.limits.fixed_batch = 9;
    EXPECT_THROW((void)Profile(s, schema), std::invalid_argument);
}
} // namespace didpix::apps::autolabel
