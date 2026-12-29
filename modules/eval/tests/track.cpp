#include <didpix/eval/track.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::eval {
TEST(Track, GapAndCutControlIdentityChanges) {
    Event a{Status::hit, Prediction{{1, 90}, 2, 1}, Truth{{1, 8}, 2}, .8};
    Event b{Status::miss, {}, Truth{{2, 8}, 2}, {}};
    Event c{Status::hit, Prediction{{3, 99}, 2, 1}, Truth{{3, 8}, 2}, .6};
    std::array f{Frame{1, 1, false, {&a, 1}}, Frame{2, 2, false, {&b, 1}},
                 Frame{3, 5, false, {&c, 1}}};
    auto r = track(f);
    ASSERT_EQ(r.switches.size(), 1u);
    EXPECT_EQ(r.switches[0].previous, 90u);
    EXPECT_EQ(r.fragments, 1u);
    EXPECT_DOUBLE_EQ(*r.mota.value, 1. / 3);
    EXPECT_DOUBLE_EQ(*r.mean_similarity.value, .7);
    EXPECT_TRUE(track(f, 3).switches.empty());
    f[2].cut = true;
    EXPECT_TRUE(track(f).switches.empty());
}

TEST(Track, TimeAndSampleValidation) {
    std::array f{Frame{1, 0, false, {}}, Frame{2, 0, false, {}}};
    EXPECT_THROW((void)track(f), std::invalid_argument);
    f[1].cut = true;
    EXPECT_EQ(track(f).mota.reason, Missing::no_references);
    f[1].sample = 1;
    EXPECT_THROW((void)track(f), std::invalid_argument);
}
} // namespace didpix::eval
