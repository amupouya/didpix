#include <didpix/apps/evaluator/track.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Track, RestoreTimelineAndResetOnCuts) {
    data::Ref a{{1, 2}, 1}, b{{1, 1}, 1}, c{{1, 3}, 1};
    Roster r({}, eval::Split::test, {{a, 1, 1}, {b, 1, 1}, {c, 1, 1}});
    geo::XYXY z{0, 0, 3, 3};
    Predictions p{{}, {a, b, c}, {{{a, 2, 7, z}, .2}, {{c, 4, 7, z}, .9}}};
    Labels t{{}, {a, b, c}, {{{a, 9, 7, z}}, {{c, 9, 7, z}}}};
    Detection d(Evidence(r, {{}, {7}}, p, t));
    Instant timeline[]{{a, 10}, {b, 12, false, true}, {c, 15}};
    auto result = track(d, timeline, 5);
    EXPECT_EQ(result.missing, 1u);
    EXPECT_EQ(result.switch_samples, (std::vector<data::Ref>{c}));
    EXPECT_EQ(result.score.switches[0].previous, 2u);
    EXPECT_EQ(result.score.mota.value, .5);
    EXPECT_TRUE(track(d, timeline, 4).score.switches.empty());
    timeline[2].cut = true;
    EXPECT_TRUE(track(d, timeline).score.switches.empty());
    timeline[2].missing = true;
    EXPECT_THROW((void)track(d, timeline), std::invalid_argument);
}

TEST(Track, RequireSceneBoundariesAndCompleteTimeline) {
    data::Ref a{{1, 1}, 1}, b{{1, 2}, 1};
    Detection d(Evidence(Roster({}, eval::Split::test, {{a, 1, 1}, {b, 2, 1}}), {{}, {7}},
                         {{}, {a, b}, {}}, {{}, {a, b}, {}}));
    Instant frames[]{{a, 10}, {b, 12}};
    EXPECT_THROW((void)track(d, frames), std::invalid_argument);
    EXPECT_THROW((void)track(d, {frames, 1}), std::invalid_argument);
}

TEST(Track, MissingViewCannotContainAnIgnoredReference) {
    data::Ref a{{1, 4}, 1};
    Object o{a, 1, 7, geo::XYXY{0, 0, 1, 1}};
    Detection run(Evidence(Roster({}, eval::Split::test, {{a, 1, 2}}), {{}, {7}}, {{}, {a}, {}},
                           {{}, {a}, {{o, eval::Use::ignore}}}));
    Instant view{a, 10, false, true};
    EXPECT_THROW((void)track(run, {&view, 1}), std::invalid_argument);
}

} // namespace didpix::apps::evaluator
