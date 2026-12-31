#include "fixture.hpp"
#include <didpix/apps/autolabel/local.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
TEST(Local, MixedProfilesAndFixedTailRefusedBeforeDispatch) {
    auto s = test::spec(Task::classify, Route::local);
    s.limits.fixed_batch = 2;
    auto p = std::make_shared<const Profile>(s, *test::schema());
    auto t = test::ticket();
    t.profile = p;
    EXPECT_THROW(detail::check({&t, 1}, p, Route::local), std::length_error);
    std::array requests{t, test::ticket(2)};
    EXPECT_THROW(detail::check(requests, p, Route::local), std::invalid_argument);
}
} // namespace didpix::apps::autolabel
