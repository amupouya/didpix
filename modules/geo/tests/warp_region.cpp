#include <didpix/geo/warp.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace {

using namespace didpix::geo;

TEST(WarpRegion, ShearNeedsTheFullQuadrilateral) {
    Map2 shear({1, 1, 0, 0, 1, 0, 0, 0, 1});
    auto q = warp(shear, XYXY{0, 0, 4, 2});
    EXPECT_EQ(q.vertices, (Quad{{{0, 0}, {4, 0}, {6, 2}, {2, 2}}}));
    EXPECT_EQ(q.envelope, (XYXY{0, 0, 6, 2}));
    EXPECT_FALSE(q.axis_aligned);
    const auto part = clip(q, {0, 0, 2, 2});
    EXPECT_NEAR(area(part.pieces), 2, 1e-14);
    EXPECT_EQ(part.fraction, .25);
    EXPECT_EQ(clip(q, {0, 0, 6, 2}).fraction, 1.);
    EXPECT_EQ(clip(q, {6, 0, 8, 2}).fraction, 0.);
    EXPECT_FALSE(from_corners(q.vertices));
}

TEST(WarpRegion, TwelveObjectsKeepTheirSourceIndices) {
    XYXY boxes[12];
    WarpedBox mapped[12];
    VisibleRegion out[12];
    for (int i = 0; i < 12; ++i) {
        boxes[i] = {10. * i, 1, 10. * i + 8, 9};
    }
    const auto map = crop({20, 0});
    warp(map, boxes, mapped);
    warp_clip(map, boxes, {0, 0, 74, 10}, out);
    unsigned removed = 0;
    for (int i = 0; i < 12; ++i) {
        EXPECT_TRUE(mapped[i].axis_aligned);
        EXPECT_EQ(mapped[i].envelope.x1, 10 * i - 20);
        const bool gone = i < 2 || i >= 10;
        EXPECT_EQ(out[i].pieces.empty(), gone);
        EXPECT_EQ(out[i].fraction, gone ? 0. : i == 9 ? .5 : 1.);
        removed += out[i].pieces.empty();
    }
    EXPECT_EQ(removed, 4u);
    EXPECT_THROW(warp(map, boxes, {}), std::invalid_argument);
    EXPECT_THROW((void)warp(map, XYXY{4, 5, 3, 7}), std::invalid_argument);
}

TEST(WarpRegion, OrientedBoxesAndQuarterTurns) {
    const OBB boxes[]{{2, 3, 4, 2, 0}, {2, 3, 4, 2, .56}};
    const auto quarter = rotate(std::numbers::pi / 2, {4, 4});
    auto m = Map2{};
    for (int i = 0; i < 4; ++i) {
        m = then(m, quarter);
    }
    WarpedBox mapped[2];
    warp(m, boxes, mapped);
    EXPECT_EQ(mapped[0].vertices, corners(boxes[0]));
    EXPECT_EQ(mapped[1].vertices, corners(boxes[1]));
    VisibleRegion out[2];
    warp_clip(quarter, boxes, {5, -10, 20, 20}, out);
    for (const auto &part : out) {
        ASSERT_TRUE(part.fraction);
        EXPECT_NEAR(*part.fraction, .5, 1e-13);
    }
}

TEST(WarpRegion, ReflectionKeepsHoleRolesAndObjectSlots) {
    const Polys objects[]{{{{{0, 0}, {6, 0}, {6, 6}, {0, 6}}, {{{2, 2}, {4, 2}, {4, 4}, {2, 4}}}}},
                          {}};
    const auto mirror = flip({10, 10}, true, false);
    auto result = warp(mirror, objects[0]);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].shell.front(), (Point2{10, 0}));
    EXPECT_EQ(result[0].holes.front().front(), (Point2{8, 2}));
    EXPECT_EQ(area(result), 32);
    VisibleRegion rows[2];
    warp_clip(mirror, objects, {4, 0, 7, 6}, rows);
    EXPECT_EQ(rows[0].fraction, .5);
    EXPECT_FALSE(rows[1].fraction);
    EXPECT_EQ(area(rows[0].pieces), 16);
    EXPECT_THROW((void)warp(mirror, Polys{{{{0, 0}, {3, 3}, {0, 3}, {3, 0}}, {}}}),
                 std::invalid_argument);
}

TEST(WarpRegion, HorizonCheckedPerConnectedComponent) {
    Map2 m({0, 0, 1, 0, 1, 0, 1, 0, 0});
    EXPECT_THROW((void)warp(m, XYXY{-1, 1, 1, 2}), std::domain_error);
    EXPECT_THROW((void)warp(m, XYXY{0, 1, 1, 2}), std::domain_error);
    Polys input{{{{-2, 0}, {-1, 0}, {-1, 1}, {-2, 1}}, {}}, {{{1, 0}, {2, 0}, {2, 1}, {1, 1}}, {}}};
    EXPECT_EQ(warp(m, input).size(), 2u);
    input[0].shell[1].x = .3;
    EXPECT_THROW((void)warp(m, input), std::domain_error);
}

} // namespace
