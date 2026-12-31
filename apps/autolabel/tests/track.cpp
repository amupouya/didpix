#include "fixture.hpp"
#include <didpix/apps/autolabel/track.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
namespace {
auto track_ticket() {
    auto t = test::ticket();
    t.profile = std::make_shared<const Profile>(test::spec(Task::track), *test::schema());
    t.pin.context.target = ann::ObjectKey{5, 1};
    t.pin.source.subject.object = data::Focus{4, {5, 1}};
    return t;
}

ann::Keyframe key(scene::Time time, bool generated = true) {
    return {{0, time},
            time + 10,
            std::make_shared<const ann::Attachment>(
                ann::Attachment{1, {5, 1}, 2, {3}, geo::XYXY{0, 0, 1, 1}}),
            ann::Visibility::visible,
            false,
            generated};
}

TEST(Track, VariableRateAssociationStopsAtProtectedAnchor) {
    auto t = track_ticket();
    auto locked = key(50, false);
    locked.locked = true;
    ann::Track track(7, 5, {key(0, false), locked});
    Association rows[] = {{1, 7, key(14)}, {2, 7, key(38)}, {3, 7, key(51)}};
    auto r = extend(t, track, {{0, 0}, 0, 24, 100}, rows);
    EXPECT_EQ(r.barrier, Barrier::protected_key);
    ASSERT_EQ(r.accepted, 2u);
    EXPECT_EQ(r.proposal->keys()[2].tick, 48);
    EXPECT_TRUE(r.proposal->keys().back().locked);
    EXPECT_EQ(track.keys().size(), 2u);
    rows[1].key = key(14);
    EXPECT_EQ(extend(t, track, {{0, 0}, 0, 24, 100}, rows).barrier, Barrier::out_of_order);
}

TEST(Track, BackwardGapAndUnknownAssociation) {
    auto t = track_ticket();
    ann::Track track(7, 5, {key(100, false)});
    Association rows[] = {{9, 7, key(80)}, {8, {}, key(70)}};
    EXPECT_EQ(extend(t, track, {{0, 100}, 10, 20, 50, true}, rows).barrier, Barrier::ambiguous);
    rows[0].gap = true;
    auto r = extend(t, track, {{0, 100}, 10, 20, 50, true}, rows);
    EXPECT_EQ(r.barrier, Barrier::gap);
    EXPECT_FALSE(r.proposal);
}
} // namespace
} // namespace didpix::apps::autolabel
