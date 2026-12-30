#include <didpix/apps/debugger/coords.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Coords, CroppedPixelsAreNeverReconstructed) {
    Capture c(Session({}, {{5, {{1, 2}, 1}}}));
    c.record({1, {}, 0, {{{}, 5}}, {}, {}, pipe::crop_map({8, 6}, {4, 3}, 2, 1)});
    c.record({2, {}, 0, {{1, 0}}});
    Timeline t(std::move(c));
    Hop hops[]{{{1}}, {{2}, true}};
    auto path = coordinates(t, 5, {8, 6}, hops);
    ASSERT_TRUE(path);
    EXPECT_EQ(path->backward({0, 0}), (geo::Point2{2, 1}));
    EXPECT_FALSE(path->forward({6, 1}));
    EXPECT_THROW((void)inverse(*path), std::invalid_argument);
    hops[1].preserves = false;
    EXPECT_FALSE(coordinates(t, 5, {8, 6}, hops));
}

TEST(Coords, InvertMirrorAndRejectDisconnectedPaths) {
    Capture c(Session({}, {{0, {{1, 2}, 1}}}));
    pipe::Placement flip{{8, 6}, {8, 6}, geo::flip({8, 6}, true, false)};
    c.record({1, {}, 0, {{{}, 0}}, {}, {}, flip});
    c.record({2, {}, 0, {{{}, 0}}, {}, {}, flip});
    Timeline t(std::move(c));
    Hop hops[]{{{1}}, {{2}}};
    auto path = coordinates(t, 0, {8, 6}, {hops, 1});
    ASSERT_TRUE(path);
    EXPECT_EQ(geo::map_point(inverse(*path), {1, 2}).point, (geo::Point2{7, 2}));
    EXPECT_THROW((void)coordinates(t, 0, {8, 6}, hops), std::invalid_argument);
}

} // namespace didpix::apps::debugger
