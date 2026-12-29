#include <didpix/apps/annotator/track.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

namespace {

auto shape(double x) {
    return std::make_shared<const ann::Attachment>(
        ann::Attachment{3, {5, 1}, 2, {1}, geo::XYXY{x, 0, x + 1, 1}});
}

} // namespace

TEST(Track, VariableRateAndCoincidentFrames) {
    media::Stamp stamps[]{{0}, {10}, {10}, {40}, {}};
    media::Timeline video({1, 1000}, stamps);
    Timeline t{video, 2};
    ann::Track track(
        1, 5, {{{2, 0}, 0, shape(0), ann::Visibility::occluded}, {{2, 40000000}, 40, shape(8)}});
    auto pin = frame(video, 2, 2);
    EXPECT_EQ(pin.ordinal, 2u);
    EXPECT_EQ(pin.time, 10000000);
    auto value = t.sample(track, pin, 40000000);
    EXPECT_EQ(std::get<geo::XYXY>(*value.geometry).x1, 2);
    EXPECT_THROW((void)t.resolve(frame(video, 2, 4)), std::invalid_argument);
    pin.pts = 20;
    EXPECT_THROW((void)t.resolve(pin), std::invalid_argument);
}

TEST(Track, BothDirectionsLocksAndSplitLineage) {
    media::Stamp stamps[]{{0}, {1}, {2}, {3}, {4}};
    media::Timeline video({}, stamps);
    Timeline t{video, 0};
    auto f = [&](size_t i) { return frame(video, 0, i); };
    ann::Track track(
        1, 5, {{{0, 2}, 2, shape(2)}, {{0, 4}, 4, shape(4), ann::Visibility::visible, true}});
    Candidate candidates[]{{f(1), shape(1)}, {f(3), shape(3)}};
    auto preview = propagate(t, track, f(2), candidates, 2);
    EXPECT_EQ(preview.keys().size(), 4u);
    auto changed = t.correct(preview, f(2), shape(8));
    EXPECT_EQ(changed.keys().size(), 2u);
    EXPECT_TRUE(changed.keys().back().locked);
    EXPECT_THROW((void)t.correct(preview, f(4), shape(7)), std::invalid_argument);
    auto [a, b] = t.split(preview, f(3), 2, 3);
    auto joined = a.merge(b, 4);
    EXPECT_EQ(joined.parents().size(), 2u);
    EXPECT_EQ(joined.keys().size(), 4u);
    candidates[1].pin.segment = 1;
    EXPECT_THROW((void)propagate(t, track, f(2), candidates, 2), std::invalid_argument);
}

} // namespace didpix::apps::annotator
